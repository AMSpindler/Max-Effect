/*
 * ui_theme.c
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Shared styles and widget factories (see ui_theme.h).
 *
 * Focus model: exactly one thing on screen is highlighted - the focused row
 * gets a purple-tinted background and a bright purple bar on its left edge.
 * Everything else is a calm dark surface.
 */
#include "ui_theme.h"

static lv_style_t st_screen;
static lv_style_t st_list;
static lv_style_t st_row;
static lv_style_t st_row_focus;
static lv_style_t st_row_disabled;
static lv_style_t st_card;
static lv_style_t st_pill;

static bool theme_ready = false;

/* Focus highlight glides between rows instead of jumping */
static const lv_style_prop_t row_trans_props[] = {
    LV_STYLE_BG_COLOR, LV_STYLE_BG_GRAD_COLOR,
    LV_STYLE_BORDER_WIDTH, LV_STYLE_SHADOW_OPA,
    0
};
static lv_style_transition_dsc_t row_trans;

lv_color_t UI_Tint(uint32_t hex, uint8_t amount)
{
    return lv_color_mix(lv_color_hex(hex), lv_color_hex(UI_COL_SURFACE), amount);
}

uint32_t UI_EffectColorHex(effect e)
{
    switch (e)
    {
        case E_DISTORTION: return UI_COL_DISTORTION;
        case E_REVERB:     return UI_COL_REVERB;
        case E_DELAY:      return UI_COL_DELAY;
        case E_PITCH:      return UI_COL_PITCH;
        case E_WAH:        return UI_COL_WAH;
        default:           return UI_COL_MUTED;
    }
}

lv_color_t UI_EffectColor(effect e)
{
    return lv_color_hex(UI_EffectColorHex(e));
}

const char *UI_EffectShort(effect e)
{
    switch (e)
    {
        case E_DISTORTION: return "DST";
        case E_REVERB:     return "REV";
        case E_DELAY:      return "DLY";
        case E_PITCH:      return "PIT";
        case E_WAH:        return "WAH";
        default:           return "---";
    }
}

void UI_Theme_Init(void)
{
    if (theme_ready)
        return;

    lv_display_t *disp = lv_display_get_default();

    lv_theme_t *theme = lv_theme_default_init(
        disp,
        lv_color_hex(UI_COL_ACCENT),
        lv_color_hex(UI_COL_ON),
        true,
        UI_FONT_BODY);

    lv_display_set_theme(disp, theme);

    /* Screen */
    lv_style_init(&st_screen);
    lv_style_set_bg_color(&st_screen, lv_color_hex(UI_COL_BG));
    lv_style_set_bg_opa(&st_screen, LV_OPA_COVER);
    lv_style_set_text_color(&st_screen, lv_color_hex(UI_COL_TEXT));
    lv_style_set_text_font(&st_screen, UI_FONT_BODY);

    /* List container (transparent, vertical flex).  The padding leaves
     * room for the focus glow, which would otherwise be clipped. */
    lv_style_init(&st_list);
    lv_style_set_pad_hor(&st_list, 4);
    lv_style_set_pad_ver(&st_list, 4);
    lv_style_set_pad_row(&st_list, UI_ROW_GAP);

    lv_style_transition_dsc_init(&row_trans, row_trans_props,
                                 lv_anim_path_ease_out, 120, 0, NULL);

    /* Row */
    lv_style_init(&st_row);
    lv_style_set_bg_color(&st_row, lv_color_hex(UI_COL_SURFACE));
    lv_style_set_bg_grad_color(&st_row, lv_color_hex(UI_COL_SURFACE));
    lv_style_set_bg_grad_dir(&st_row, LV_GRAD_DIR_HOR);
    lv_style_set_bg_opa(&st_row, LV_OPA_COVER);
    lv_style_set_radius(&st_row, 10);
    lv_style_set_pad_left(&st_row, 12);
    lv_style_set_pad_right(&st_row, 10);
    lv_style_set_pad_ver(&st_row, 0);
    lv_style_set_pad_column(&st_row, 8);
    lv_style_set_border_width(&st_row, 0);
    lv_style_set_border_color(&st_row, lv_color_hex(UI_COL_ACCENT));
    lv_style_set_border_side(&st_row, LV_BORDER_SIDE_LEFT);
    lv_style_set_shadow_width(&st_row, 10);
    lv_style_set_shadow_color(&st_row, lv_color_hex(UI_COL_ACCENT));
    lv_style_set_shadow_opa(&st_row, LV_OPA_TRANSP);
    lv_style_set_text_color(&st_row, lv_color_hex(UI_COL_TEXT));
    lv_style_set_transition(&st_row, &row_trans);

    /* Focused row: purple gradient fading to the right, accent bar on
     * the left and a soft purple glow */
    lv_style_init(&st_row_focus);
    lv_style_set_bg_color(&st_row_focus, UI_Tint(UI_COL_ACCENT, 110));
    lv_style_set_bg_grad_color(&st_row_focus, lv_color_hex(UI_COL_SURFACE));
    lv_style_set_border_width(&st_row_focus, 4);
    lv_style_set_shadow_opa(&st_row_focus, LV_OPA_30);
    lv_style_set_text_color(&st_row_focus, lv_color_white());
    lv_style_set_transition(&st_row_focus, &row_trans);

    /* Disabled row: dimmed */
    lv_style_init(&st_row_disabled);
    lv_style_set_bg_opa(&st_row_disabled, LV_OPA_40);
    lv_style_set_text_color(&st_row_disabled, lv_color_hex(UI_COL_MUTED));

    /* Card: subtle top-lit gradient + hairline border */
    lv_style_init(&st_card);
    lv_style_set_bg_color(&st_card, lv_color_hex(UI_COL_RAISED));
    lv_style_set_bg_grad_color(&st_card, lv_color_hex(UI_COL_SURFACE));
    lv_style_set_bg_grad_dir(&st_card, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&st_card, LV_OPA_COVER);
    lv_style_set_radius(&st_card, 12);
    lv_style_set_pad_all(&st_card, 10);
    lv_style_set_border_width(&st_card, 1);
    lv_style_set_border_color(&st_card, lv_color_hex(UI_COL_RAISED));
    lv_style_set_text_color(&st_card, lv_color_hex(UI_COL_TEXT));

    /* Pill */
    lv_style_init(&st_pill);
    lv_style_set_radius(&st_pill, LV_RADIUS_CIRCLE);
    lv_style_set_bg_opa(&st_pill, LV_OPA_COVER);
    lv_style_set_pad_hor(&st_pill, 8);
    lv_style_set_pad_ver(&st_pill, 2);
    lv_style_set_text_font(&st_pill, UI_FONT_SMALL);

    theme_ready = true;
}

/* ---- Basic building blocks --------------------------------------------- */

static lv_obj_t *UI_Plain_Create(lv_obj_t *parent)
{
    lv_obj_t *o = lv_obj_create(parent);

    lv_obj_remove_style_all(o);
    lv_obj_set_scrollable(o, false);
    lv_obj_set_clickable(o, false);

    return o;
}

lv_obj_t *UI_Label_Create(lv_obj_t *parent, const lv_font_t *font,
                          uint32_t color, const char *text)
{
    lv_obj_t *label = lv_label_create(parent);

    lv_obj_set_style_text_font(label, font, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(color), 0);
    lv_label_set_text(label, text != NULL ? text : "");

    return label;
}

void UI_Label_SetUpper(lv_obj_t *label, const char *text)
{
    char buf[40];
    uint32_t i = 0;

    for (; text != NULL && text[i] != '\0' && i < sizeof buf - 1; i++)
    {
        char c = text[i];
        buf[i] = (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
    }

    buf[i] = '\0';
    lv_label_set_text(label, buf);
}

static lv_obj_t *UI_Gradient_Box(lv_obj_t *parent, int32_t x, int32_t y,
                                 int32_t w, int32_t h,
                                 lv_color_t from, lv_color_t to,
                                 lv_grad_dir_t dir)
{
    lv_obj_t *o = UI_Plain_Create(parent);

    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(o, from, 0);
    lv_obj_set_style_bg_grad_color(o, to, 0);
    lv_obj_set_style_bg_grad_dir(o, dir, 0);

    return o;
}

lv_obj_t *UI_Screen_Create(const char *title,
                           lv_obj_t **title_out,
                           lv_obj_t **subtitle_out)
{
    lv_obj_t *screen = lv_obj_create(NULL);

    lv_obj_remove_style_all(screen);
    lv_obj_add_style(screen, &st_screen, 0);
    lv_obj_set_scrollable(screen, false);

    lv_color_t bg = lv_color_hex(UI_COL_BG);
    lv_color_t accent = lv_color_hex(UI_COL_ACCENT);

    /* Header band: faint purple glow at the top fading into the background */
    UI_Gradient_Box(screen, 0, 0, UI_SCREEN_W, UI_HEADER_H - 2,
                    lv_color_mix(accent, bg, 40), bg, LV_GRAD_DIR_VER);

    /* Underline that glows in the middle and fades out at both ends */
    UI_Gradient_Box(screen, UI_SCREEN_W / 2 - 100, UI_HEADER_H - 3, 100, 2,
                    bg, accent, LV_GRAD_DIR_HOR);
    UI_Gradient_Box(screen, UI_SCREEN_W / 2, UI_HEADER_H - 3, 100, 2,
                    accent, bg, LV_GRAD_DIR_HOR);

    /* Centered title: stays clear of the rounded corners and of the
     * battery icon in the top-right corner. */
    lv_obj_t *t = UI_Label_Create(screen, UI_FONT_TITLE, UI_COL_TEXT, "");

    UI_Label_SetUpper(t, title);
    lv_obj_set_width(t, 150);
    lv_obj_set_style_text_align(t, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_letter_space(t, 2, 0);
    lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 7);

    lv_obj_t *s = UI_Label_Create(screen, UI_FONT_SMALL, UI_COL_TEXT_2, "");

    lv_obj_set_width(s, 210);
    lv_obj_set_style_text_align(s, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(s, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_align(s, LV_ALIGN_TOP_MID, 0, 26);

    if (title_out != NULL)    *title_out = t;
    if (subtitle_out != NULL) *subtitle_out = s;

    return screen;
}

lv_obj_t *UI_Footer_Create(lv_obj_t *screen, const char *text)
{
    lv_obj_t *f = UI_Label_Create(screen, UI_FONT_SMALL, UI_COL_MUTED, text);

    lv_obj_set_width(f, 200);
    lv_obj_set_style_text_align(f, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(f, LV_ALIGN_BOTTOM_MID, 0, -5);

    return f;
}

lv_obj_t *UI_List_Create(lv_obj_t *screen, int32_t y, int32_t h)
{
    lv_obj_t *list = lv_obj_create(screen);

    lv_obj_remove_style_all(list);
    lv_obj_add_style(list, &st_list, 0);
    lv_obj_set_pos(list, UI_SIDE_PAD, y);
    lv_obj_set_size(list, UI_CONTENT_W, h);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_elastic(list, false);
    lv_obj_set_scroll_momentum(list, false);
    lv_obj_set_clickable(list, false);

    return list;
}

lv_obj_t *UI_Row_Create(lv_obj_t *list, lv_group_t *group,
                        const char *icon, const char *text,
                        lv_obj_t **value_out)
{
    lv_obj_t *row = lv_obj_create(list);

    lv_obj_remove_style_all(row);
    lv_obj_add_style(row, &st_row, 0);
    lv_obj_add_style(row, &st_row_focus, LV_STATE_FOCUSED);
    lv_obj_add_style(row, &st_row_disabled, LV_STATE_DISABLED);

    lv_obj_set_size(row, lv_pct(100), UI_ROW_H);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_scrollable(row, false);
    lv_obj_set_scroll_on_focus(row, true);

    /* Child 0: icon (always present so its index is fixed) */
    lv_obj_t *ic = lv_label_create(row);

    lv_label_set_text(ic, icon != NULL ? icon : "");
    lv_obj_set_width(ic, 18);
    lv_obj_set_style_text_align(ic, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_hidden(ic, icon == NULL);

    /* Main text (grows) */
    lv_obj_t *label = lv_label_create(row);

    lv_label_set_text(label, text != NULL ? text : "");
    lv_obj_set_flex_grow(label, 1);
    lv_label_set_long_mode(label, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_set_user_data(row, label);

    /* Right-aligned value */
    lv_obj_t *value = lv_label_create(row);

    lv_label_set_text(value, "");
    lv_obj_set_style_text_color(value, lv_color_hex(UI_COL_TEXT_2), 0);
    lv_obj_set_style_text_align(value, LV_TEXT_ALIGN_RIGHT, 0);

    if (value_out != NULL)
        *value_out = value;

    if (group != NULL)
        lv_group_add_obj(group, row);

    return row;
}

lv_obj_t *UI_Row_Icon(lv_obj_t *row)
{
    return lv_obj_get_child(row, 0);
}

lv_obj_t *UI_Row_Text(lv_obj_t *row)
{
    return (lv_obj_t *)lv_obj_get_user_data(row);
}

lv_obj_t *UI_Row_AddSwatch(lv_obj_t *row, lv_color_t color)
{
    lv_obj_t *sw = UI_Plain_Create(row);

    lv_obj_set_size(sw, 10, 10);
    lv_obj_set_style_radius(sw, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(sw, color, 0);
    lv_obj_set_style_bg_opa(sw, LV_OPA_COVER, 0);
    lv_obj_move_to_index(sw, 1);            /* right after the icon slot */

    return sw;
}

lv_obj_t *UI_Card_Create(lv_obj_t *parent)
{
    lv_obj_t *card = lv_obj_create(parent);

    lv_obj_remove_style_all(card);
    lv_obj_add_style(card, &st_card, 0);
    lv_obj_set_scrollable(card, false);
    lv_obj_set_clickable(card, false);

    return card;
}

void UI_Pill_Set(lv_obj_t *pill, const char *text, uint32_t color)
{
    lv_label_set_text(pill, text);
    lv_obj_set_style_bg_color(pill, UI_Tint(color, 70), 0);
    lv_obj_set_style_text_color(pill, lv_color_hex(color), 0);
}

lv_obj_t *UI_Pill_Create(lv_obj_t *parent, const char *text, uint32_t color)
{
    lv_obj_t *pill = lv_label_create(parent);

    lv_obj_add_style(pill, &st_pill, 0);
    UI_Pill_Set(pill, text, color);

    return pill;
}

lv_obj_t *UI_Dot_Create(lv_obj_t *parent, int32_t size, uint32_t color)
{
    lv_obj_t *dot = UI_Plain_Create(parent);

    lv_obj_set_size(dot, size, size);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(dot, lv_color_hex(color), 0);

    return dot;
}

lv_obj_t *UI_Bar_Create(lv_obj_t *parent, int32_t w, int32_t h, uint32_t color)
{
    lv_obj_t *bar = lv_bar_create(parent);

    lv_obj_remove_style_all(bar);
    lv_obj_set_size(bar, w, h);
    lv_bar_set_range(bar, 0, 1000);

    lv_obj_set_style_bg_color(bar, lv_color_hex(UI_COL_RAISED), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, LV_RADIUS_CIRCLE, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_bg_grad_dir(bar, LV_GRAD_DIR_HOR, LV_PART_INDICATOR);
    UI_Bar_SetColor(bar, color);

    lv_obj_set_clickable(bar, false);

    return bar;
}

void UI_Bar_SetColor(lv_obj_t *bar, uint32_t color)
{
    /* Indicator brightens towards its tip */
    lv_color_t c = lv_color_hex(color);

    lv_obj_set_style_bg_color(bar, c, LV_PART_INDICATOR);
    lv_obj_set_style_bg_grad_color(bar, lv_color_mix(lv_color_white(), c, 110),
                                   LV_PART_INDICATOR);
}

void UI_Bar_SetGradient(lv_obj_t *bar, uint32_t from, uint32_t to)
{
    lv_obj_set_style_bg_color(bar, lv_color_hex(from), LV_PART_INDICATOR);
    lv_obj_set_style_bg_grad_color(bar, lv_color_hex(to), LV_PART_INDICATOR);
}

/* ---- Encoder groups ------------------------------------------------------ */

lv_group_t *UI_Group_Create(void)
{
    lv_group_t *g = lv_group_create();

    lv_group_set_wrap(g, false);

    return g;
}

void UI_Group_Step(lv_group_t *group, bool next)
{
    if (group == NULL)
        return;

    if (next)
        lv_group_focus_next(group);
    else
        lv_group_focus_prev(group);
}
