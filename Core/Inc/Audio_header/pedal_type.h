/*
pedals_type.h
Shared data types for the system
Contains effect types, parameters, and preset definitions
*/


#ifndef PEDAL_TYPE_H
#define PEDAL_TYPE_H
#include <stdint.h>
#include <stdbool.h>

#define NUM_EFFECTS 5 /*Number of effects supported by the pedal*/
#define NUM_PRESET_BANKS 4 //4 user (editable) preset banks
#define FACTORY_BANK NUM_PRESET_BANKS // read-only bank of preconfigured presets
#define NUM_BANKS (NUM_PRESET_BANKS + 1) // user banks + factory bank
#define NUM_LEVER_INPUTS 6
#define NUM_PRESETS (NUM_BANKS * NUM_LEVER_INPUTS)
#define PITCH_MAX_OCT 1.0f /* pitch shift range: +-1 octave (DSP, menu, storage) */
/*Audio effects supported by the pedal*/
typedef enum{
   E_BYPASS,
   E_DISTORTION,
   E_REVERB,
   E_DELAY,
   E_PITCH,
   E_WAH
} effect;

/*Effect parameters. Settings vary by effect type*/
typedef struct{
	bool enable;
	float* settings;
} params;

// Effect chain struct
typedef struct {
    effect effect_type;
    params effect_params;
} effect_pair;

/*Preset struct -> */
typedef struct{
//   uint8_t preset_id; /*preset identifier if we have multiple presets*/
	uint8_t length;		// chain length
	effect_pair* chain;
} Preset;
/*
Distortion effect parameters
   float gain_boost; // 0.0 - 40.0
   float level;  // -40.0 - 0

Reverb effect Parameters
   float room(size)/feedback gain; // 0.7 - 0.98
   float damp/decay;  // 0.1 - 0.5
   float mix; // 0.0 - 1.0 (0 = all dry, 1 = all wet)
   float gain; // 0.0 - 60.0 dB (output level)

"EchoKing" for Cleveland Music Co. Hothouse DIY DSP Platform
Simplified and converted to C
Delay effect parameters (echo)
   float Blend; // 0.0 - 1.0
   float Sustain; // 0.0 - 1.1
   float Time; // 50.0 - 672.0 ms
   float Record; // 0.1 - 2.0
   float Tone; // 1739.25 - 17392.53 Hz
   float WowFlut; // 0.0 - 1.0

   Mode; //ENUM(Normal SOS) using Normal

Shift effect parameters
   float octave/shift; // -1.0 - 1.0 (PITCH_MAX_OCT)
   float feedback/decay/intensity; // 0.0 - 0.9

Wah effect parameters
   float frequencyset/postion; // 0-100
   float mix; // 0.0 - 1.0 (0 = all dry, 1 = all wah)
   float gain; // 0.0 - 60.0 dB (output level)
*/


#endif
