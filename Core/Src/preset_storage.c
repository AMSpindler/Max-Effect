/*
 * preset_storage.c
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * User presets in internal flash.
 *
 *  - Two 8 KB sectors (62 and 63 of bank 1) are written alternately (A/B).
 *  - Each copy = data block at the start of the sector + a 16-byte commit
 *    record (magic, version, sequence, CRC) in the sector's last flash word.
 *    The commit record is written last, so a copy interrupted by power loss
 *    is ignored and the previous one is used.
 *  - The data is stored by value (no pointers), so it is independent of how
 *    the chain entries are arranged in RAM.
 *
 * Only the user banks are stored; the factory bank is rebuilt from code.
 */
#include "preset_storage.h"
#include "main.h"
#include "pedal_type.h"
#include "pedal_effect.h"
#include "ui_effects.h"

#include <string.h>
#include <math.h>

extern Preset presets[NUM_PRESETS];
extern effect preset_whammy_targets[NUM_PRESETS];
extern bool preset_whammy_auto_enabled[NUM_PRESETS];
extern int8_t active_preset_bank;

#define STORE_SECTOR_A      62U
#define STORE_ADDR_A        0x0807C000UL
#define STORE_SECTOR_SIZE   0x2000UL            /* 8 KB */
#define STORE_FLASHWORD     16U                 /* 128-bit program unit */

#define STORE_MAGIC         0x5350584DUL        /* "MXPS" */
#define STORE_VERSION       2U  /* 2: reverb/wah use mix + gain instead of dry/wet */
#define STORE_VERSION_DRYWET 1U /* older layout, converted on load */

#define USER_PRESETS        (NUM_PRESET_BANKS * NUM_LEVER_INPUTS)

#define CHECK_MS            500U
#define SETTLE_MS           1000U

typedef struct {
    uint8_t type;
    uint8_t enable;
    uint8_t pad[2];
    float   v[PEDAL_MAX_SETTINGS];
} store_fx_t;

typedef struct {
    uint8_t    length;
    uint8_t    whammy_target;
    uint8_t    whammy_auto;
    uint8_t    pad;
    store_fx_t fx[NUM_EFFECTS];
} store_preset_t;

typedef struct {
    int8_t         active_bank;
    uint8_t        pad[3];
    store_preset_t p[USER_PRESETS];
} store_data_t;

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t seq;
    uint32_t crc;
} store_commit_t;

_Static_assert(sizeof(store_commit_t) == STORE_FLASHWORD, "commit = one flash word");
_Static_assert(sizeof(store_data_t) + STORE_FLASHWORD <= STORE_SECTOR_SIZE,
               "preset data must fit one sector");

/* Rounded up to whole flash words for programming */
#define DATA_WORDS  ((sizeof(store_data_t) + STORE_FLASHWORD - 1) / STORE_FLASHWORD)

static union {
    store_data_t d;
    uint8_t      raw[DATA_WORDS * STORE_FLASHWORD];
} image __attribute__((aligned(16)));

static uint32_t saved_crc = 0;      /* CRC of what flash holds now */
static uint32_t saved_seq = 0;
static uint8_t  next_sector = 0;    /* 0 = A, 1 = B */

static uint32_t pending_crc = 0;    /* last CRC seen that differs from flash */
static uint32_t pending_since = 0;
static uint32_t last_check = 0;
static uint8_t  failures = 0;       /* give up after a few failed writes */

#define MAX_FAILURES 3

/* ---------------------------------------------------------------------- */

static uint32_t crc32(const uint8_t *p, uint32_t n)
{
    uint32_t c = 0xFFFFFFFFUL;

    while (n--)
    {
        c ^= *p++;
        for (int k = 0; k < 8; k++)
            c = (c >> 1) ^ (0xEDB88320UL & (0U - (c & 1U)));
    }

    return ~c;
}

static uint32_t sector_addr(uint8_t which)
{
    return STORE_ADDR_A + which * STORE_SECTOR_SIZE;
}

static const store_commit_t *sector_commit(uint8_t which)
{
    return (const store_commit_t *)(sector_addr(which) + STORE_SECTOR_SIZE
                                    - STORE_FLASHWORD);
}

static bool sector_valid(uint8_t which)
{
    const store_commit_t *c = sector_commit(which);

    return c->magic == STORE_MAGIC &&
           (c->version == STORE_VERSION || c->version == STORE_VERSION_DRYWET) &&
           c->crc == crc32((const uint8_t *)sector_addr(which),
                           sizeof(store_data_t));
}

/* Current RAM state -> image */
static void build_image(void)
{
    memset(&image, 0, sizeof image);

    image.d.active_bank = active_preset_bank;

    for (int s = 0; s < USER_PRESETS; s++)
    {
        store_preset_t *dst = &image.d.p[s];
        const Preset *src = &presets[s];

        dst->whammy_target = (uint8_t)preset_whammy_targets[s];
        dst->whammy_auto = preset_whammy_auto_enabled[s] ? 1 : 0;

        if (src->chain == NULL)
            continue;

        uint8_t len = src->length > NUM_EFFECTS ? NUM_EFFECTS : src->length;

        dst->length = len;

        for (uint8_t i = 0; i < len; i++)
        {
            const effect_pair *fx = &src->chain[i];

            dst->fx[i].type = (uint8_t)fx->effect_type;
            dst->fx[i].enable = fx->effect_params.enable ? 1 : 0;

            if (fx->effect_params.settings != NULL)
                memcpy(dst->fx[i].v, fx->effect_params.settings,
                       sizeof dst->fx[i].v);
        }
    }
}

static bool preset_valid(const store_preset_t *p)
{
    if (p->length > NUM_EFFECTS || p->whammy_target > E_WAH || p->whammy_auto > 1)
        return false;

    for (uint8_t i = 0; i < p->length; i++)
    {
        const store_fx_t *fx = &p->fx[i];

        if (fx->type < E_DISTORTION || fx->type > E_WAH || fx->enable > 1)
            return false;

        for (int k = 0; k < PEDAL_MAX_SETTINGS; k++)
            if (!isfinite(fx->v[k]))
                return false;
    }

    return true;
}

/* Version 1 presets stored separate dry and wet levels.  Turn them into the
 * equal-power mix (0..1) and output gain (dB) that give about the same sound. */
static void drywet_to_mix_gain(float *mix_dry, float *gain_wet, float wet_scale)
{
    float dry = *mix_dry;
    float wet = *gain_wet * wet_scale;
    float mix = atan2f(wet, dry) * (2.0f / 3.14159265f);
    float level = hypotf(dry, wet);
    float gain = level > 0.0f ? 20.0f * log10f(level) : 0.0f;

    *mix_dry  = mix < 0.0f ? 0.0f : (mix > 1.0f ? 1.0f : mix);
    *gain_wet = gain < 0.0f ? 0.0f : (gain > 60.0f ? 60.0f : roundf(gain));
}

static bool write_sector(uint8_t which, uint32_t seq, uint32_t crc)
{
    uint32_t addr = sector_addr(which);
    uint32_t err = 0;
    bool ok = true;

    FLASH_EraseInitTypeDef erase = {
        .TypeErase = FLASH_TYPEERASE_SECTORS,
        .Banks = FLASH_BANK_1,
        .Sector = STORE_SECTOR_A + which,
        .NbSectors = 1,
#if defined(FLASH_CR_PSIZE)
        .VoltageRange = FLASH_VOLTAGE_RANGE_3,
#endif
    };

    store_commit_t commit __attribute__((aligned(16))) = {
        .magic = STORE_MAGIC,
        .version = STORE_VERSION,
        .seq = seq,
        .crc = crc,
    };

    HAL_FLASH_Unlock();

    if (HAL_FLASHEx_Erase(&erase, &err) != HAL_OK)
        ok = false;

    /* Data first ... */
    for (uint32_t w = 0; ok && w < DATA_WORDS; w++)
    {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_FLASHWORD,
                              addr + w * STORE_FLASHWORD,
                              (uint32_t)&image.raw[w * STORE_FLASHWORD]) != HAL_OK)
            ok = false;
    }

    /* ... commit record last */
    if (ok &&
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_FLASHWORD,
                          (uint32_t)sector_commit(which),
                          (uint32_t)&commit) != HAL_OK)
        ok = false;

    HAL_FLASH_Lock();

    /* The D-cache may still hold the old contents of this sector */
    SCB_InvalidateDCache_by_Addr((void *)addr, STORE_SECTOR_SIZE);

    return ok && sector_valid(which);
}

/* ---------------------------------------------------------------------- */

bool Preset_Storage_Load(void)
{
    SCB_InvalidateDCache_by_Addr((void *)STORE_ADDR_A, 2 * STORE_SECTOR_SIZE);

    bool valid_a = sector_valid(0);
    bool valid_b = sector_valid(1);
    int use = -1;

    if (valid_a && valid_b)
        use = (sector_commit(1)->seq > sector_commit(0)->seq) ? 1 : 0;
    else if (valid_a)
        use = 0;
    else if (valid_b)
        use = 1;

    if (use < 0)
    {
        /* Nothing stored yet: remember the defaults as "saved" so the first
         * write happens only once something is actually changed. */
        build_image();
        saved_crc = crc32((const uint8_t *)&image.d, sizeof image.d);
        saved_seq = 0;
        next_sector = 0;
        return false;
    }

    const store_data_t *d = (const store_data_t *)sector_addr((uint8_t)use);
    bool old_drywet = sector_commit((uint8_t)use)->version == STORE_VERSION_DRYWET;

    saved_seq = sector_commit((uint8_t)use)->seq;
    next_sector = (uint8_t)(use ^ 1);

    for (int s = 0; s < USER_PRESETS; s++)
    {
        const store_preset_t *p = &d->p[s];

        if (!preset_valid(p))
            continue;               /* keep the blank default for this slot */

        effect_pair chain[NUM_EFFECTS];
        float values[NUM_EFFECTS][PEDAL_MAX_SETTINGS];

        for (uint8_t i = 0; i < p->length; i++)
        {
            memcpy(values[i], p->fx[i].v, sizeof values[i]);

            /* Presets saved when the pitch range was +-2 octaves */
            if (p->fx[i].type == E_PITCH)
            {
                if (values[i][0] >  PITCH_MAX_OCT) values[i][0] =  PITCH_MAX_OCT;
                if (values[i][0] < -PITCH_MAX_OCT) values[i][0] = -PITCH_MAX_OCT;
            }

            /* Presets saved with separate dry/wet sliders */
            if (old_drywet && p->fx[i].type == E_REVERB)
                drywet_to_mix_gain(&values[i][2], &values[i][3], 1.5f);
            else if (old_drywet && p->fx[i].type == E_WAH)
                drywet_to_mix_gain(&values[i][1], &values[i][2], 1.0f);

            chain[i].effect_type = (effect)p->fx[i].type;
            chain[i].effect_params.enable = p->fx[i].enable != 0;
            chain[i].effect_params.settings = values[i];
        }

        save_preset(presets, (uint8_t)s, chain, p->length);

        preset_whammy_targets[s] = (effect)p->whammy_target;
        preset_whammy_auto_enabled[s] = p->whammy_auto != 0;
    }

    if (d->active_bank >= -1 && d->active_bank <= FACTORY_BANK)
        active_preset_bank = d->active_bank;

    /* Compare against what RAM now holds (invalid slots excluded) */
    build_image();
    saved_crc = crc32((const uint8_t *)&image.d, sizeof image.d);

    return true;
}

void Preset_Storage_Service(void)
{
    uint32_t now = HAL_GetTick();

    if (now - last_check < CHECK_MS)
        return;

    last_check = now;

    build_image();

    uint32_t crc = crc32((const uint8_t *)&image.d, sizeof image.d);

    if (crc == saved_crc)
    {
        pending_crc = 0;
        return;
    }

    /* Wait until the change has settled, and never write mid-edit */
    if (crc != pending_crc)
    {
        pending_crc = crc;
        pending_since = now;
        return;
    }

    if (now - pending_since < SETTLE_MS || UI_Effects_IsPresetMode() ||
        failures >= MAX_FAILURES)
        return;

    if (write_sector(next_sector, saved_seq + 1, crc))
    {
        saved_seq++;
        saved_crc = crc;
        next_sector ^= 1;
        failures = 0;
    }
    else
    {
        /* Keep targeting the same sector: the other one still holds the
         * last good copy and must not be erased. */
        failures++;
    }

    pending_crc = 0;
}
