//
//  bridge_t.m
//  macOSVST2Instrument
//
//  Created by Andrew John Best on 9/18/17.
//
//

#include <mutex>
#include "audioeffectx.h"
#import "bridge.h"
#include "vstxsynth.h"

@implementation bridge_t

- (instancetype) init {
    self = [super init];
    if (self) {
        mySynth = NULL;
        self.currentPresetName = @"init";
    }
    return self;
}

- (void) setSynth:(void*)synth {
    mySynth = synth;
    self.currentPresetName = @"Default";
}

- (void) setPresetNameToGUIFromDSP: (const char*)presetName {
    if (self) {
        self.currentPresetName = [NSString stringWithUTF8String:presetName];
    }
}

- (float) getParameterToGUIFromDSP: (int)index {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        return synth->getParameter(index);
    }
    else {
        return -1.0;
    }
}

- (int) getNumParametersToGUIFromDSP {
    return kNumParams;
}

- (int) getProgram {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        return synth->getProgram();
    }
    return -1;
}

- (int) getNumPrograms {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        return synth->getNumPrograms();
    }
    return -1;
}

- (void) setProgram: (int)program {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        synth->setProgram(program);
    }
}

- (void) refreshProgram {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        synth->refreshProgram();
    }
}

// %GENERATE_PRESETS%
// Preset Names
- (void) setPresetToGUIFromDSP: (int)preset {
    switch (preset) {
    case 0: self.currentPresetName = @"Default"; break;
    case 1: self.currentPresetName = @"Bass - 80s Bass"; break;
    case 2: self.currentPresetName = @"Bass - Accelerator"; break;
    case 3: self.currentPresetName = @"Bass - Bassic"; break;
    case 4: self.currentPresetName = @"Bass - Big Bottom"; break;
    case 5: self.currentPresetName = @"Bass - Bombasstic"; break;
    case 6: self.currentPresetName = @"Bass - Bright Bass"; break;
    case 7: self.currentPresetName = @"Bass - Classic Talking"; break;
    case 8: self.currentPresetName = @"Bass - Destructoid"; break;
    case 9: self.currentPresetName = @"Bass - Detuned Double"; break;
    case 10: self.currentPresetName = @"Bass - Dirty Bass"; break;
    case 11: self.currentPresetName = @"Bass - Double Decker"; break;
    case 12: self.currentPresetName = @"Bass - Fisticuffs"; break;
    case 13: self.currentPresetName = @"Bass - Funky Rez"; break;
    case 14: self.currentPresetName = @"Bass - Gut Punch"; break;
    case 15: self.currentPresetName = @"Bass - Hi Rez"; break;
    case 16: self.currentPresetName = @"Bass - Hollow Bass"; break;
    case 17: self.currentPresetName = @"Bass - Keeper"; break;
    case 18: self.currentPresetName = @"Bass - Lo Rez"; break;
    case 19: self.currentPresetName = @"Bass - Low Pro"; break;
    case 20: self.currentPresetName = @"Bass - Nice One"; break;
    case 21: self.currentPresetName = @"Bass - Night Drive"; break;
    case 22: self.currentPresetName = @"Bass - Nostalgia"; break;
    case 23: self.currentPresetName = @"Bass - Perky"; break;
    case 24: self.currentPresetName = @"Bass - Space Base"; break;
    case 25: self.currentPresetName = @"Bass - Stereo Bass"; break;
    case 26: self.currentPresetName = @"Bass - Tardis Time"; break;
    case 27: self.currentPresetName = @"Bass - Ultrathin"; break;
    case 28: self.currentPresetName = @"Bass - Upright"; break;
    case 29: self.currentPresetName = @"Bright Lead - Big Muff"; break;
    case 30: self.currentPresetName = @"Bright Lead - Blamsaw"; break;
    case 31: self.currentPresetName = @"Bright Lead - Bowed Saw"; break;
    case 32: self.currentPresetName = @"Bright Lead - Broken Trim Pot"; break;
    case 33: self.currentPresetName = @"Bright Lead - Busy Monday"; break;
    case 34: self.currentPresetName = @"Bright Lead - Classic Rock"; break;
    case 35: self.currentPresetName = @"Bright Lead - Cubic Power"; break;
    case 36: self.currentPresetName = @"Bright Lead - ELP vs ELO"; break;
    case 37: self.currentPresetName = @"Bright Lead - Envelope Check"; break;
    case 38: self.currentPresetName = @"Bright Lead - Evolution"; break;
    case 39: self.currentPresetName = @"Bright Lead - Faceball 2000"; break;
    case 40: self.currentPresetName = @"Bright Lead - Freezer Burn"; break;
    case 41: self.currentPresetName = @"Bright Lead - Manheim Christmas"; break;
    case 42: self.currentPresetName = @"Bright Lead - Master Switch"; break;
    case 43: self.currentPresetName = @"Bright Lead - Mild FM"; break;
    case 44: self.currentPresetName = @"Bright Lead - Modern Jazz"; break;
    case 45: self.currentPresetName = @"Bright Lead - Noise to Signal"; break;
    case 46: self.currentPresetName = @"Bright Lead - Octavized"; break;
    case 47: self.currentPresetName = @"Bright Lead - Old School"; break;
    case 48: self.currentPresetName = @"Bright Lead - Patch Chord"; break;
    case 49: self.currentPresetName = @"Bright Lead - Prog Piano"; break;
    case 50: self.currentPresetName = @"Bright Lead - Resonant Fourths"; break;
    case 51: self.currentPresetName = @"Bright Lead - Rhythmic Filter"; break;
    case 52: self.currentPresetName = @"Bright Lead - Rhythmic Wave"; break;
    case 53: self.currentPresetName = @"Bright Lead - Rock Opera"; break;
    case 54: self.currentPresetName = @"Bright Lead - Shake n Bake"; break;
    case 55: self.currentPresetName = @"Bright Lead - Snarky"; break;
    case 56: self.currentPresetName = @"Bright Lead - Space Lead"; break;
    case 57: self.currentPresetName = @"Bright Lead - Squelch"; break;
    case 58: self.currentPresetName = @"Bright Lead - Super Saw"; break;
    case 59: self.currentPresetName = @"Bright Lead - Sync Summoned"; break;
    case 60: self.currentPresetName = @"Bright Lead - Take Five"; break;
    case 61: self.currentPresetName = @"Bright Lead - Three Square"; break;
    case 62: self.currentPresetName = @"Bright Lead - Trombone"; break;
    case 63: self.currentPresetName = @"Bright Lead - Ultralight"; break;
    case 64: self.currentPresetName = @"Bright Lead - Wave Shaper"; break;
    case 65: self.currentPresetName = @"Bright Lead - Whiz Kid"; break;
    case 66: self.currentPresetName = @"Bright Lead - Wide Open"; break;
    case 67: self.currentPresetName = @"Electro Bass - Americano EX"; break;
    case 68: self.currentPresetName = @"Electro Bass - Armadillo EX"; break;
    case 69: self.currentPresetName = @"Electro Bass - Attitude Bass EX"; break;
    case 70: self.currentPresetName = @"Electro Bass - Baking Bass EX"; break;
    case 71: self.currentPresetName = @"Electro Bass - Barber Pole EX"; break;
    case 72: self.currentPresetName = @"Electro Bass - Big Boss EX"; break;
    case 73: self.currentPresetName = @"Electro Bass - Bigger Badder EX"; break;
    case 74: self.currentPresetName = @"Electro Bass - Bossy Major EX"; break;
    case 75: self.currentPresetName = @"Electro Bass - Butter Bass EX"; break;
    case 76: self.currentPresetName = @"Electro Bass - CMOS EX"; break;
    case 77: self.currentPresetName = @"Electro Bass - Chipper EX"; break;
    case 78: self.currentPresetName = @"Electro Bass - Classic Rez EX"; break;
    case 79: self.currentPresetName = @"Electro Bass - Cruel Squarer EX"; break;
    case 80: self.currentPresetName = @"Electro Bass - Damped Square EX"; break;
    case 81: self.currentPresetName = @"Electro Bass - Data Packet EX"; break;
    case 82: self.currentPresetName = @"Electro Bass - Detroit Minor EX"; break;
    case 83: self.currentPresetName = @"Electro Bass - Dial In EX"; break;
    case 84: self.currentPresetName = @"Electro Bass - Don't Tell EX"; break;
    case 85: self.currentPresetName = @"Electro Bass - Electro Saw EX"; break;
    case 86: self.currentPresetName = @"Electro Bass - Error Code EX"; break;
    case 87: self.currentPresetName = @"Electro Bass - Funkd Bass EX"; break;
    case 88: self.currentPresetName = @"Electro Bass - Ghastly Bass EX"; break;
    case 89: self.currentPresetName = @"Electro Bass - Go Fourth EX"; break;
    case 90: self.currentPresetName = @"Electro Bass - Hauser EX"; break;
    case 91: self.currentPresetName = @"Electro Bass - Imagine EX"; break;
    case 92: self.currentPresetName = @"Electro Bass - Keen Bass EX"; break;
    case 93: self.currentPresetName = @"Electro Bass - Lectro EX"; break;
    case 94: self.currentPresetName = @"Electro Bass - Lush Bass EX"; break;
    case 95: self.currentPresetName = @"Electro Bass - Mellow Bass EX"; break;
    case 96: self.currentPresetName = @"Electro Bass - Meta Square EX"; break;
    case 97: self.currentPresetName = @"Electro Bass - Moto Bass EX"; break;
    case 98: self.currentPresetName = @"Electro Bass - New School EX"; break;
    case 99: self.currentPresetName = @"Electro Bass - Nightmare EX"; break;
    case 100: self.currentPresetName = @"Electro Bass - POW Bass EX"; break;
    case 101: self.currentPresetName = @"Electro Bass - Quacker EX"; break;
    case 102: self.currentPresetName = @"Electro Bass - Rubbery EX"; break;
    case 103: self.currentPresetName = @"Electro Bass - Saw Alert EX"; break;
    case 104: self.currentPresetName = @"Electro Bass - Sawy Bass EX"; break;
    case 105: self.currentPresetName = @"Electro Bass - Squaring Bass EX"; break;
    case 106: self.currentPresetName = @"Electro Bass - Stringent EX"; break;
    case 107: self.currentPresetName = @"Electro Bass - Talker EX"; break;
    case 108: self.currentPresetName = @"Electro Bass - The Foundation EX"; break;
    case 109: self.currentPresetName = @"Electro Bass - Toadstool EX"; break;
    case 110: self.currentPresetName = @"Electro Bass - Tom Cat EX"; break;
    case 111: self.currentPresetName = @"Electro Bass - Trinity EX"; break;
    case 112: self.currentPresetName = @"Electro Bass - Ultran EX"; break;
    case 113: self.currentPresetName = @"Electro Bass - Upset Bass EX"; break;
    case 114: self.currentPresetName = @"Electro Bass - What If EX"; break;
    case 115: self.currentPresetName = @"Electro Bass - Wub Wub Bass EX"; break;
    case 116: self.currentPresetName = @"Electro Bass - Yet Another House EX"; break;
    case 117: self.currentPresetName = @"FX - Blast"; break;
    case 118: self.currentPresetName = @"FX - Broken Drum"; break;
    case 119: self.currentPresetName = @"FX - Broken Gong"; break;
    case 120: self.currentPresetName = @"FX - Documentary"; break;
    case 121: self.currentPresetName = @"FX - Droplets"; break;
    case 122: self.currentPresetName = @"FX - FM Fade"; break;
    case 123: self.currentPresetName = @"FX - FM Rez"; break;
    case 124: self.currentPresetName = @"FX - Filter Noise"; break;
    case 125: self.currentPresetName = @"FX - Future Jazz"; break;
    case 126: self.currentPresetName = @"FX - Hammer Time"; break;
    case 127: self.currentPresetName = @"FX - Kick"; break;
    case 128: self.currentPresetName = @"FX - Knocker"; break;
    case 129: self.currentPresetName = @"FX - Rhythmic Chord"; break;
    case 130: self.currentPresetName = @"FX - Slow Fade"; break;
    case 131: self.currentPresetName = @"FX - Slowly Dying"; break;
    case 132: self.currentPresetName = @"FX - THX 1337"; break;
    case 133: self.currentPresetName = @"FX - Wave"; break;
    case 134: self.currentPresetName = @"Perc Lead - 80s Hit"; break;
    case 135: self.currentPresetName = @"Perc Lead - B4"; break;
    case 136: self.currentPresetName = @"Perc Lead - Cheeseball"; break;
    case 137: self.currentPresetName = @"Perc Lead - Cubic Rez"; break;
    case 138: self.currentPresetName = @"Perc Lead - Monoclav"; break;
    case 139: self.currentPresetName = @"Perc Lead - Neon"; break;
    case 140: self.currentPresetName = @"Perc Lead - Nosey"; break;
    case 141: self.currentPresetName = @"Perc Lead - Original Hip"; break;
    case 142: self.currentPresetName = @"Perc Lead - Panning Bells"; break;
    case 143: self.currentPresetName = @"Perc Lead - Pizzacato"; break;
    case 144: self.currentPresetName = @"Perc Lead - Plucked Glass"; break;
    case 145: self.currentPresetName = @"Perc Lead - Plucked Triangles"; break;
    case 146: self.currentPresetName = @"Perc Lead - Redonkulous Rez"; break;
    case 147: self.currentPresetName = @"Perc Lead - Rez Attack"; break;
    case 148: self.currentPresetName = @"Perc Lead - Slow Filter"; break;
    case 149: self.currentPresetName = @"Perc Lead - Stop Watch"; break;
    case 150: self.currentPresetName = @"Perc Lead - Thumb Piano"; break;
    case 151: self.currentPresetName = @"Perc Lead - Velocity Rez"; break;
    case 152: self.currentPresetName = @"Soft Lead - Acid Jazz"; break;
    case 153: self.currentPresetName = @"Soft Lead - Chick Filet"; break;
    case 154: self.currentPresetName = @"Soft Lead - Detune Sweep"; break;
    case 155: self.currentPresetName = @"Soft Lead - Educational TV"; break;
    case 156: self.currentPresetName = @"Soft Lead - Either"; break;
    case 157: self.currentPresetName = @"Soft Lead - English Horn"; break;
    case 158: self.currentPresetName = @"Soft Lead - Half The Man"; break;
    case 159: self.currentPresetName = @"Soft Lead - High Fives"; break;
    case 160: self.currentPresetName = @"Soft Lead - High Fours"; break;
    case 161: self.currentPresetName = @"Soft Lead - Lazy Sunday"; break;
    case 162: self.currentPresetName = @"Soft Lead - Mellow Jello"; break;
    case 163: self.currentPresetName = @"Soft Lead - Silky"; break;
    case 164: self.currentPresetName = @"Soft Lead - Simple Sync"; break;
    case 165: self.currentPresetName = @"Soft Lead - Singing Mod Wheel"; break;
    case 166: self.currentPresetName = @"Soft Lead - Single Serving"; break;
    case 167: self.currentPresetName = @"Soft Lead - Skinny"; break;
    case 168: self.currentPresetName = @"Soft Lead - Slow Saw"; break;
    case 169: self.currentPresetName = @"Soft Lead - Smooth Glide"; break;
    case 170: self.currentPresetName = @"Soft Lead - Switched On"; break;
    case 171: self.currentPresetName = @"Soft Lead - Sync Rez"; break;
    case 172: self.currentPresetName = @"Soft Lead - Touch Tone"; break;
    case 173: self.currentPresetName = @"Soft Lead - Tri Tone"; break;
    case 174: self.currentPresetName = @"Soft Lead - Triangular"; break;
    case 175: self.currentPresetName = @"Soft Lead - Tricky"; break;
    case 176: self.currentPresetName = @"Soft Lead - Ultrasmooth"; break;
    case 177: self.currentPresetName = @"Soft Lead - Vibrato Thirds"; break;
    case 178: self.currentPresetName = @"Soft Lead - Wind Tunnel"; break;
    case 179: self.currentPresetName = @"Synthwave - BA Carpenter EX"; break;
    case 180: self.currentPresetName = @"Synthwave - BA Dark Sustain EX"; break;
    case 181: self.currentPresetName = @"Synthwave - BA Deep Stab EX"; break;
    case 182: self.currentPresetName = @"Synthwave - BA Division EX"; break;
    case 183: self.currentPresetName = @"Synthwave - BA Founders EX"; break;
    case 184: self.currentPresetName = @"Synthwave - BA Hard EX"; break;
    case 185: self.currentPresetName = @"Synthwave - BA Harsh EX"; break;
    case 186: self.currentPresetName = @"Synthwave - BA Heth Saley EX"; break;
    case 187: self.currentPresetName = @"Synthwave - BA New Retro EX"; break;
    case 188: self.currentPresetName = @"Synthwave - BA Overdriven EX"; break;
    case 189: self.currentPresetName = @"Synthwave - BA Prodigal EX"; break;
    case 190: self.currentPresetName = @"Synthwave - BA Puncher EX"; break;
    case 191: self.currentPresetName = @"Synthwave - BA Reso EX"; break;
    case 192: self.currentPresetName = @"Synthwave - BA Rogue Sync EX"; break;
    case 193: self.currentPresetName = @"Synthwave - BA Space Cowboy EX"; break;
    case 194: self.currentPresetName = @"Synthwave - BA Staccato EX"; break;
    case 195: self.currentPresetName = @"Synthwave - BA Sweep EX"; break;
    case 196: self.currentPresetName = @"Synthwave - BA Three Saws EX"; break;
    case 197: self.currentPresetName = @"Synthwave - BA Tough EX"; break;
    case 198: self.currentPresetName = @"Synthwave - BA Turbo Star EX"; break;
    case 199: self.currentPresetName = @"Synthwave - LD Ancient Relic EX"; break;
    case 200: self.currentPresetName = @"Synthwave - LD Blade Brass EX"; break;
    case 201: self.currentPresetName = @"Synthwave - LD Chip Tune EX"; break;
    case 202: self.currentPresetName = @"Synthwave - LD Elegant EX"; break;
    case 203: self.currentPresetName = @"Synthwave - LD Fifth Element EX"; break;
    case 204: self.currentPresetName = @"Synthwave - LD Hard Sync EX"; break;
    case 205: self.currentPresetName = @"Synthwave - LD Octave Saws EX"; break;
    case 206: self.currentPresetName = @"Synthwave - LD Odyssey EX"; break;
    case 207: self.currentPresetName = @"Synthwave - LD Poodles EX"; break;
    case 208: self.currentPresetName = @"Synthwave - LD Progressive EX"; break;
    case 209: self.currentPresetName = @"Synthwave - LD Pulse Width EX"; break;
    case 210: self.currentPresetName = @"Synthwave - LD Source EX"; break;
    case 211: self.currentPresetName = @"Synthwave - LD Splash Wave EX"; break;
    case 212: self.currentPresetName = @"Synthwave - LD Tape Lead EX"; break;
    case 213: self.currentPresetName = @"Synthwave - LD Unstable EX"; break;
    case 214: self.currentPresetName = @"Synthwave - SY Berlin School EX"; break;
    case 215: self.currentPresetName = @"Synthwave - SY Crystal EX"; break;
    case 216: self.currentPresetName = @"Synthwave - SY Gentle Night EX"; break;
    case 217: self.currentPresetName = @"Synthwave - SY High Life EX"; break;
    case 218: self.currentPresetName = @"Synthwave - SY New Retro Wave EX"; break;
    case 219: self.currentPresetName = @"Synthwave - SY Noise Fall EX"; break;
    case 220: self.currentPresetName = @"Synthwave - SY Noise Rise EX"; break;
    case 221: self.currentPresetName = @"Synthwave - SY Overtone EX"; break;
    case 222: self.currentPresetName = @"Synthwave - SY Resonating EX"; break;
    case 223: self.currentPresetName = @"Synthwave - SY Ricochet EX"; break;
    case 224: self.currentPresetName = @"Synthwave - SY Savvy EX"; break;
    case 225: self.currentPresetName = @"Synthwave - SY Sid Trill EX"; break;
    case 226: self.currentPresetName = @"Synthwave - SY Simple Saw EX"; break;
    case 227: self.currentPresetName = @"Synthwave - SY Synthwave EX"; break;
    case 228: self.currentPresetName = @"Synthwave - SY Thin Picker EX"; break;
}
}

// %END_GENERATE_PRESETS%

- (void) beginEditing: (int)index {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        synth->beginEdit(index);
    }
}

- (void) endEditing: (int)index {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        synth->endEdit(index);
    }
}

- (void) MIDILearn: (int)index {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        synth->MIDILearn(index);
    }
}

- (void) MIDIForget: (int)index {
    if (mySynth) {
        VstXSynth *synth = (VstXSynth*)mySynth;
        synth->MIDIForget(index);
    }
}

- (void) setGateLEDToGUIFromDSP: (int)value {
    self.gate_led = value;
}

// %GENERATE%
- (void) setParameterToDSPFromGUI: (int)index value:(float)value {
    if (mySynth == NULL) return;
    VstXSynth *synth = (VstXSynth*)mySynth;
    if (index == PITCH_RANGE) { synth->setParameterAutomated(index, value); }
    if (index == PITCH_BEND) { synth->setParameterAutomated(index, value); }
    if (index == MOD_WHEEL) { synth->setParameterAutomated(index, value); }
    if (index == LFO_RATE_NORMAL) { synth->setParameterAutomated(index, value); }
    if (index == LFO_RATE_SYNCED) { synth->setParameterAutomated(index, value); }
    if (index == LFO_SYNC) { synth->setParameterAutomated(index, value); }
    if (index == FINE_TUNE) { synth->setParameterAutomated(index, value); }
    if (index == GLIDE_RATE) { synth->setParameterAutomated(index, value); }
    if (index == MW_SOURCE) { synth->setParameterAutomated(index, value); }
    if (index == MW_DESTINATION) { synth->setParameterAutomated(index, value); }
    if (index == MW_SHAPING) { synth->setParameterAutomated(index, value); }
    if (index == MW_AMOUNT) { synth->setParameterAutomated(index, value); }
    if (index == ON_SOURCE) { synth->setParameterAutomated(index, value); }
    if (index == ON_DESTINATION) { synth->setParameterAutomated(index, value); }
    if (index == ON_SHAPING) { synth->setParameterAutomated(index, value); }
    if (index == ON_AMOUNT) { synth->setParameterAutomated(index, value); }
    if (index == OSC1_OCTAVE) { synth->setParameterAutomated(index, value); }
    if (index == OSC1_WAVE) { synth->setParameterAutomated(index, value); }
    if (index == ONE_TWO_SYNC) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_FREQ_NORMAL) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_FREQ_SENSITIVE) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_FREQ_SEMITONES) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_OCTAVE) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_WAVE) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_FREQ_NORMAL) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_FREQ_SENSITIVE) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_FREQ_SEMITONES) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_OCTAVE) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_WAVE) { synth->setParameterAutomated(index, value); }
    if (index == THREE_ONE_FM) { synth->setParameterAutomated(index, value); }
    if (index == THREE_KB_CONTROL) { synth->setParameterAutomated(index, value); }
    if (index == THREE_FREQUENCY) { synth->setParameterAutomated(index, value); }
    if (index == OSC1_MIX) { synth->setParameterAutomated(index, value); }
    if (index == OSC1_ON) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_MIX) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_ON) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_MIX) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_ON) { synth->setParameterAutomated(index, value); }
    if (index == NOISE_MIX) { synth->setParameterAutomated(index, value); }
    if (index == NOISE_ON) { synth->setParameterAutomated(index, value); }
    if (index == CUTOFF) { synth->setParameterAutomated(index, value); }
    if (index == SPACING) { synth->setParameterAutomated(index, value); }
    if (index == RESONANCE) { synth->setParameterAutomated(index, value); }
    if (index == RESONANCE_COMPENSATION) { synth->setParameterAutomated(index, value); }
    if (index == KB_CONT_AMOUNT) { synth->setParameterAutomated(index, value); }
    if (index == MODE) { synth->setParameterAutomated(index, value); }
    if (index == FILTER_ATTACK) { synth->setParameterAutomated(index, value); }
    if (index == FILTER_DECAY) { synth->setParameterAutomated(index, value); }
    if (index == FILTER_SUSTAIN) { synth->setParameterAutomated(index, value); }
    if (index == FILTER_RELEASE) { synth->setParameterAutomated(index, value); }
    if (index == FILTER_AMOUNT) { synth->setParameterAutomated(index, value); }
    if (index == VOLUME_ATTACK) { synth->setParameterAutomated(index, value); }
    if (index == VOLUME_DECAY) { synth->setParameterAutomated(index, value); }
    if (index == VOLUME_SUSTAIN) { synth->setParameterAutomated(index, value); }
    if (index == VOLUME_RELEASE) { synth->setParameterAutomated(index, value); }
    if (index == MASTER_VOLUME) { synth->setParameterAutomated(index, value); }
    if (index == MW_PGM_SOURCE) { synth->setParameterAutomated(index, value); }
    if (index == MW_PGM_DEST) { synth->setParameterAutomated(index, value); }
    if (index == MW_PGM_SHAPING) { synth->setParameterAutomated(index, value); }
    if (index == ON_PGM_SOURCE) { synth->setParameterAutomated(index, value); }
    if (index == ON_PGM_DEST) { synth->setParameterAutomated(index, value); }
    if (index == ON_PGM_SHAPING) { synth->setParameterAutomated(index, value); }
    if (index == LP_POLES) { synth->setParameterAutomated(index, value); }
    if (index == HP_POLES) { synth->setParameterAutomated(index, value); }
    if (index == FILTER_CIRCUIT) { synth->setParameterAutomated(index, value); }
    if (index == NOISE_CIRCUIT) { synth->setParameterAutomated(index, value); }
    if (index == GATE) { synth->setParameterAutomated(index, value); }
    if (index == KB_MODE) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_FREQ_SENSITIVITY) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_FREQ_SENSITIVITY) { synth->setParameterAutomated(index, value); }
    if (index == GLIDE_ON) { synth->setParameterAutomated(index, value); }
    if (index == RELEASE_ON) { synth->setParameterAutomated(index, value); }
    if (index == OSC1_STRETCH) { synth->setParameterAutomated(index, value); }
    if (index == OSC2_STRETCH) { synth->setParameterAutomated(index, value); }
    if (index == OSC3_STRETCH) { synth->setParameterAutomated(index, value); }
    if (index == DRIFT_AMOUNT) { synth->setParameterAutomated(index, value); }
}

- (void) setParameterToGUIFromDSP: (int)index value:(float)value {
        if (index == PITCH_RANGE) self.pitch_range = value;
        if (index == PITCH_BEND) self.pitch_bend = value;
        if (index == MOD_WHEEL) self.mod_wheel = value;
        if (index == LFO_RATE_NORMAL) self.lfo_rate_normal = value;
        if (index == LFO_RATE_SYNCED) self.lfo_rate_synced = value;
        if (index == LFO_SYNC) self.lfo_sync = value;
        if (index == FINE_TUNE) self.fine_tune = value;
        if (index == GLIDE_RATE) self.glide_rate = value;
        if (index == MW_SOURCE) self.mw_source = value;
        if (index == MW_DESTINATION) self.mw_destination = value;
        if (index == MW_SHAPING) self.mw_shaping = value;
        if (index == MW_AMOUNT) self.mw_amount = value;
        if (index == ON_SOURCE) self.on_source = value;
        if (index == ON_DESTINATION) self.on_destination = value;
        if (index == ON_SHAPING) self.on_shaping = value;
        if (index == ON_AMOUNT) self.on_amount = value;
        if (index == OSC1_OCTAVE) self.osc1_octave = value;
        if (index == OSC1_WAVE) self.osc1_wave = value;
        if (index == ONE_TWO_SYNC) self.one_two_sync = value;
        if (index == OSC2_FREQ_NORMAL) self.osc2_freq_normal = value;
        if (index == OSC2_FREQ_SENSITIVE) self.osc2_freq_sensitive = value;
        if (index == OSC2_FREQ_SEMITONES) self.osc2_freq_semitones = value;
        if (index == OSC2_OCTAVE) self.osc2_octave = value;
        if (index == OSC2_WAVE) self.osc2_wave = value;
        if (index == OSC3_FREQ_NORMAL) self.osc3_freq_normal = value;
        if (index == OSC3_FREQ_SENSITIVE) self.osc3_freq_sensitive = value;
        if (index == OSC3_FREQ_SEMITONES) self.osc3_freq_semitones = value;
        if (index == OSC3_OCTAVE) self.osc3_octave = value;
        if (index == OSC3_WAVE) self.osc3_wave = value;
        if (index == THREE_ONE_FM) self.three_one_fm = value;
        if (index == THREE_KB_CONTROL) self.three_kb_control = value;
        if (index == THREE_FREQUENCY) self.three_frequency = value;
        if (index == OSC1_MIX) self.osc1_mix = value;
        if (index == OSC1_ON) self.osc1_on = value;
        if (index == OSC2_MIX) self.osc2_mix = value;
        if (index == OSC2_ON) self.osc2_on = value;
        if (index == OSC3_MIX) self.osc3_mix = value;
        if (index == OSC3_ON) self.osc3_on = value;
        if (index == NOISE_MIX) self.noise_mix = value;
        if (index == NOISE_ON) self.noise_on = value;
        if (index == CUTOFF) self.cutoff = value;
        if (index == SPACING) self.spacing = value;
        if (index == RESONANCE) self.resonance = value;
        if (index == RESONANCE_COMPENSATION) self.resonance_compensation = value;
        if (index == KB_CONT_AMOUNT) self.kb_cont_amount = value;
        if (index == MODE) self.mode = value;
        if (index == FILTER_ATTACK) self.filter_attack = value;
        if (index == FILTER_DECAY) self.filter_decay = value;
        if (index == FILTER_SUSTAIN) self.filter_sustain = value;
        if (index == FILTER_RELEASE) self.filter_release = value;
        if (index == FILTER_AMOUNT) self.filter_amount = value;
        if (index == VOLUME_ATTACK) self.volume_attack = value;
        if (index == VOLUME_DECAY) self.volume_decay = value;
        if (index == VOLUME_SUSTAIN) self.volume_sustain = value;
        if (index == VOLUME_RELEASE) self.volume_release = value;
        if (index == MASTER_VOLUME) self.master_volume = value;
        if (index == MW_PGM_SOURCE) self.mw_pgm_source = value;
        if (index == MW_PGM_DEST) self.mw_pgm_dest = value;
        if (index == MW_PGM_SHAPING) self.mw_pgm_shaping = value;
        if (index == ON_PGM_SOURCE) self.on_pgm_source = value;
        if (index == ON_PGM_DEST) self.on_pgm_dest = value;
        if (index == ON_PGM_SHAPING) self.on_pgm_shaping = value;
        if (index == LP_POLES) self.lp_poles = value;
        if (index == HP_POLES) self.hp_poles = value;
        if (index == FILTER_CIRCUIT) self.filter_circuit = value;
        if (index == NOISE_CIRCUIT) self.noise_circuit = value;
        if (index == GATE) self.gate = value;
        if (index == KB_MODE) self.kb_mode = value;
        if (index == OSC2_FREQ_SENSITIVITY) self.osc2_freq_sensitivity = value;
        if (index == OSC3_FREQ_SENSITIVITY) self.osc3_freq_sensitivity = value;
        if (index == GLIDE_ON) self.glide_on = value;
        if (index == RELEASE_ON) self.release_on = value;
        if (index == OSC1_STRETCH) self.osc1_stretch = value;
        if (index == OSC2_STRETCH) self.osc2_stretch = value;
        if (index == OSC3_STRETCH) self.osc3_stretch = value;
        if (index == DRIFT_AMOUNT) self.drift_amount = value;
}
// %END_GENERATE%

@end
