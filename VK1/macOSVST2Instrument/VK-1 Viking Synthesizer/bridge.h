//
//  bridge_t.h
//  macOSVST2Instrument
//
//  Created by Andrew John Best on 9/18/17.
//
//

#import <Foundation/Foundation.h>

// %GENERATE%
#define PITCH_RANGE 0
#define PITCH_BEND 1
#define MOD_WHEEL 2
#define LFO_RATE_NORMAL 3
#define LFO_RATE_SYNCED 4
#define LFO_SYNC 5
#define FINE_TUNE 6
#define GLIDE_RATE 7
#define MW_SOURCE 8
#define MW_DESTINATION 9
#define MW_SHAPING 10
#define MW_AMOUNT 11
#define ON_SOURCE 12
#define ON_DESTINATION 13
#define ON_SHAPING 14
#define ON_AMOUNT 15
#define OSC1_OCTAVE 16
#define OSC1_WAVE 17
#define ONE_TWO_SYNC 18
#define OSC2_FREQ_NORMAL 19
#define OSC2_FREQ_SENSITIVE 20
#define OSC2_FREQ_SEMITONES 21
#define OSC2_OCTAVE 22
#define OSC2_WAVE 23
#define OSC3_FREQ_NORMAL 24
#define OSC3_FREQ_SENSITIVE 25
#define OSC3_FREQ_SEMITONES 26
#define OSC3_OCTAVE 27
#define OSC3_WAVE 28
#define THREE_ONE_FM 29
#define THREE_KB_CONTROL 30
#define THREE_FREQUENCY 31
#define OSC1_MIX 32
#define OSC1_ON 33
#define OSC2_MIX 34
#define OSC2_ON 35
#define OSC3_MIX 36
#define OSC3_ON 37
#define NOISE_MIX 38
#define NOISE_ON 39
#define CUTOFF 40
#define SPACING 41
#define RESONANCE 42
#define RESONANCE_COMPENSATION 43
#define KB_CONT_AMOUNT 44
#define MODE 45
#define FILTER_ATTACK 46
#define FILTER_DECAY 47
#define FILTER_SUSTAIN 48
#define FILTER_RELEASE 49
#define FILTER_AMOUNT 50
#define VOLUME_ATTACK 51
#define VOLUME_DECAY 52
#define VOLUME_SUSTAIN 53
#define VOLUME_RELEASE 54
#define MASTER_VOLUME 55
#define MW_PGM_SOURCE 56
#define MW_PGM_DEST 57
#define MW_PGM_SHAPING 58
#define ON_PGM_SOURCE 59
#define ON_PGM_DEST 60
#define ON_PGM_SHAPING 61
#define LP_POLES 62
#define HP_POLES 63
#define FILTER_CIRCUIT 64
#define NOISE_CIRCUIT 65
#define GATE 66
#define KB_MODE 67
#define OSC2_FREQ_SENSITIVITY 68
#define OSC3_FREQ_SENSITIVITY 69
#define GLIDE_ON 70
#define RELEASE_ON 71
#define OSC1_STRETCH 72
#define OSC2_STRETCH 73
#define OSC3_STRETCH 74
#define DRIFT_AMOUNT 75

const int kNumParams = 76;

@interface bridge_t: NSObject {
    void *mySynth;
}

@property float pitch_range;
@property float pitch_bend;
@property float mod_wheel;
@property float lfo_rate_normal;
@property float lfo_rate_synced;
@property float lfo_sync;
@property float fine_tune;
@property float glide_rate;
@property float mw_source;
@property float mw_destination;
@property float mw_shaping;
@property float mw_amount;
@property float on_source;
@property float on_destination;
@property float on_shaping;
@property float on_amount;
@property float osc1_octave;
@property float osc1_wave;
@property float one_two_sync;
@property float osc2_freq_normal;
@property float osc2_freq_sensitive;
@property float osc2_freq_semitones;
@property float osc2_octave;
@property float osc2_wave;
@property float osc3_freq_normal;
@property float osc3_freq_sensitive;
@property float osc3_freq_semitones;
@property float osc3_octave;
@property float osc3_wave;
@property float three_one_fm;
@property float three_kb_control;
@property float three_frequency;
@property float osc1_mix;
@property float osc1_on;
@property float osc2_mix;
@property float osc2_on;
@property float osc3_mix;
@property float osc3_on;
@property float noise_mix;
@property float noise_on;
@property float cutoff;
@property float spacing;
@property float resonance;
@property float resonance_compensation;
@property float kb_cont_amount;
@property float mode;
@property float filter_attack;
@property float filter_decay;
@property float filter_sustain;
@property float filter_release;
@property float filter_amount;
@property float volume_attack;
@property float volume_decay;
@property float volume_sustain;
@property float volume_release;
@property float master_volume;
@property float mw_pgm_source;
@property float mw_pgm_dest;
@property float mw_pgm_shaping;
@property float on_pgm_source;
@property float on_pgm_dest;
@property float on_pgm_shaping;
@property float lp_poles;
@property float hp_poles;
@property float filter_circuit;
@property float noise_circuit;
@property float gate;
@property float kb_mode;
@property float osc2_freq_sensitivity;
@property float osc3_freq_sensitivity;
@property float glide_on;
@property float release_on;
@property float osc1_stretch;
@property float osc2_stretch;
@property float osc3_stretch;
@property float drift_amount;
// %END_GENERATE%

@property int gate_led;
@property NSString* currentPresetName;

- (void) setSynth:(void*)synth;
- (void) setGateLEDToGUIFromDSP: (int)value;
- (void) setParameterToDSPFromGUI: (int)index value:(float)value;
- (void) setParameterToGUIFromDSP: (int)index value:(float)value;
- (float) getParameterToGUIFromDSP: (int)index;
- (int) getNumParametersToGUIFromDSP;
- (void) setPresetToGUIFromDSP: (int)preset;
- (void) setPresetNameToGUIFromDSP: (const char*)presetName;
- (int) getProgram;
- (int) getNumPrograms;
- (void) setProgram: (int)program;
- (void) refreshProgram;
- (void) beginEditing: (int)index;
- (void) endEditing: (int)index;
- (void) MIDILearn: (int)index;
- (void) MIDIForget: (int)index;

@end
