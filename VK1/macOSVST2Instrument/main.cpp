// Viking Main
// Copyright 2017 Blamsoft, Inc.
#include <stdlib.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

enum tagIndex {
    // custom_properties
    instance,
    pitch_range,
    pitch_bend,
    mod_wheel,
    pressure,
    sustain,
    gate_led,
    rate_led,
    lfo_rate_normal,
    lfo_rate_synced,
    lfo_sync,
    fine_tune,
    glide_rate,
    mw_source,
    mw_destination,
    mw_shaping,
    mw_amount,
    on_source,
    on_destination,
    on_shaping,
    on_amount,
    osc1_octave,
    osc1_wave,
    one_two_sync,
    osc2_freq_normal,
    osc2_freq_sensitive,
    osc2_freq_semitones,
    osc2_octave,
    osc2_wave,
    osc3_freq_normal,
    osc3_freq_sensitive,
    osc3_freq_semitones,
    osc3_octave,
    osc3_wave,
    three_one_fm,
    three_kb_control,
    three_frequency,
    external_led,
    osc1_mix,
    osc1_on,
    osc2_mix,
    osc2_on,
    osc3_mix,
    osc3_on,
    noise_mix,
    noise_on,
    cutoff,
    spacing,
    resonance,
    resonance_compensation,
    kb_cont_amount,
    mode,
    filter_attack,
    filter_decay,
    filter_sustain,
    filter_release,
    filter_amount,
    volume_attack,
    volume_decay,
    volume_sustain,
    volume_release,
    master_volume,
    mw_pgm_source,
    mw_pgm_dest,
    mw_pgm_shaping,
    on_pgm_source,
    on_pgm_dest,
    on_pgm_shaping,
    lp_poles,
    hp_poles,
    filter_circuit,
    noise_circuit,
    gate,
    kb_mode,
    osc2_freq_sensitivity,
    osc3_freq_sensitivity,
    glide_on,
    release_on,
    osc1_stretch,
    osc2_stretch,
    osc3_stretch,
    drift_amount,
    sizeofTags,
};

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance] = (int)propertyTag;
    // Pitch Bend Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_range");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_range] = (int)propertyTag;
    // Pitch Bend
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_bend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_bend] = (int)propertyTag;
    // Mod Wheel
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_wheel");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_wheel] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pressure");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pressure] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "sustain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[sustain] = (int)propertyTag;
    // Gate LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "gate_led");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[gate_led] = (int)propertyTag;
    // Rate LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "rate_led");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[rate_led] = (int)propertyTag;
    // LFO Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_rate_normal");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_rate_normal] = (int)propertyTag;
    // LFO Rate Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_rate_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_rate_synced] = (int)propertyTag;
    // LFO Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_sync] = (int)propertyTag;
    // Fine Tune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fine_tune");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fine_tune] = (int)propertyTag;
    // Glide Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "glide_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[glide_rate] = (int)propertyTag;
    // Mod Wheel Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mw_source");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mw_source] = (int)propertyTag;
    // Mod Wheel Destination
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mw_destination");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mw_destination] = (int)propertyTag;
    // Mod Wheel Shaping
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mw_shaping");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mw_shaping] = (int)propertyTag;
    // Mod Wheel Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mw_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mw_amount] = (int)propertyTag;
    // On Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "on_source");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[on_source] = (int)propertyTag;
    // On Destination
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "on_destination");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[on_destination] = (int)propertyTag;
    // On Shaping
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "on_shaping");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[on_shaping] = (int)propertyTag;
    // On Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "on_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[on_amount] = (int)propertyTag;
    // Osc 1 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_octave] = (int)propertyTag;
    // Osc 1 Wave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_wave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_wave] = (int)propertyTag;
    // Osc 1 - Osc 2 Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "one_two_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[one_two_sync] = (int)propertyTag;
    // Osc 2 Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_normal");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_normal] = (int)propertyTag;
    // Osc 2 Frequency Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_sensitive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_sensitive] = (int)propertyTag;
    // Osc 2 Frequency Semi
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_semitones] = (int)propertyTag;
    // Osc 2 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_octave] = (int)propertyTag;
    // Osc 2 Wave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_wave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_wave] = (int)propertyTag;
    // Osc 3 Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_freq_normal");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_freq_normal] = (int)propertyTag;
    // Osc 3 Frequency Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_freq_sensitive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_freq_sensitive] = (int)propertyTag;
    // Osc 3 Frequency Semi
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_freq_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_freq_semitones] = (int)propertyTag;
    // Osc 3 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_octave] = (int)propertyTag;
    // Osc 3 Wave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_wave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_wave] = (int)propertyTag;
    // Osc 3 - Osc 1 FM
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "three_one_fm");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[three_one_fm] = (int)propertyTag;
    // Osc 3 KB Control
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "three_kb_control");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[three_kb_control] = (int)propertyTag;
    // Osc 3 Frequency Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "three_frequency");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[three_frequency] = (int)propertyTag;
    // External LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "external_led");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[external_led] = (int)propertyTag;
    // Osc 1 Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mix] = (int)propertyTag;
    // Osc 1 On
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_on] = (int)propertyTag;
    // Osc 2 Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mix] = (int)propertyTag;
    // Osc 2 On
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_on] = (int)propertyTag;
    // Osc 3 Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mix] = (int)propertyTag;
    // Osc 3 On
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_on] = (int)propertyTag;
    // Noise Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "noise_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[noise_mix] = (int)propertyTag;
    // Noise On
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "noise_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[noise_on] = (int)propertyTag;
    // Cutoff
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cutoff");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cutoff] = (int)propertyTag;
    // Spacing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "spacing");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[spacing] = (int)propertyTag;
    // Resonance
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "resonance");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[resonance] = (int)propertyTag;
    // Resonance Compensation
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "resonance_compensation");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[resonance_compensation] = (int)propertyTag;
    // Keyboard Control Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "kb_cont_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[kb_cont_amount] = (int)propertyTag;
    // Filter Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mode] = (int)propertyTag;
    // Filter Attack
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_attack");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_attack] = (int)propertyTag;
    // Filter Decay
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_decay");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_decay] = (int)propertyTag;
    // Filter Sustain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_sustain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_sustain] = (int)propertyTag;
    // Filter Release
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_release");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_release] = (int)propertyTag;
    // Amount to Filter
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_amount] = (int)propertyTag;
    // Volume Attack
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "volume_attack");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[volume_attack] = (int)propertyTag;
    // Volume Decay
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "volume_decay");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[volume_decay] = (int)propertyTag;
    // Volume Sustain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "volume_sustain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[volume_sustain] = (int)propertyTag;
    // Volume Release
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "volume_release");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[volume_release] = (int)propertyTag;
    // Master Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "master_volume");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[master_volume] = (int)propertyTag;
    // MW PGM Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mw_pgm_source");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mw_pgm_source] = (int)propertyTag;
    // MW PGM Destination
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mw_pgm_dest");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mw_pgm_dest] = (int)propertyTag;
    // MW PGM Shaping
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mw_pgm_shaping");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mw_pgm_shaping] = (int)propertyTag;
    // On PGM Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "on_pgm_source");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[on_pgm_source] = (int)propertyTag;
    // On PGM Destination
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "on_pgm_dest");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[on_pgm_dest] = (int)propertyTag;
    // On PGM Shaping
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "on_pgm_shaping");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[on_pgm_shaping] = (int)propertyTag;
    // Low Pass Poles
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lp_poles");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lp_poles] = (int)propertyTag;
    // High Pass Poles
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "hp_poles");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[hp_poles] = (int)propertyTag;
    // Filter Circuit
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_circuit");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_circuit] = (int)propertyTag;
    // Noise Circuit
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "noise_circuit");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[noise_circuit] = (int)propertyTag;
    // Gate Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "gate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[gate] = (int)propertyTag;
    // Keyboard Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "kb_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[kb_mode] = (int)propertyTag;
    // Osc 2 Frequency Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_sensitivity");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_sensitivity] = (int)propertyTag;
    // Osc 3 Frequency Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_freq_sensitivity");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_freq_sensitivity] = (int)propertyTag;
    // Glide On
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "glide_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[glide_on] = (int)propertyTag;
    // Release On
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "release_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[release_on] = (int)propertyTag;
    // Osc 1 Stretch
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_stretch");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_stretch] = (int)propertyTag;
    // Osc 2 Stretch
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_stretch");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_stretch] = (int)propertyTag;
    // Osc 3 Stretch
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_stretch");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_stretch] = (int)propertyTag;
    // Drift Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "drift_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[drift_amount] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
    TJBox_AudioSample *audio_left_samples;
    TJBox_AudioSample *audio_right_samples;
    TJBox_AudioSample *audio_left_samples_prev;
    TJBox_AudioSample *audio_right_samples_prev;
    TJBox_Value audio_in_external_buffer;
    TJBox_Value audio_out_left_buffer;
    TJBox_Value audio_out_right_buffer;
    int audio_in_external_sample_count;
    int audio_out_left_sample_count;
    int audio_out_right_sample_count;
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    dsp_t *dsp_prev;
    bool crossfade;
    float crossfade_counter;
    float crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    SetupDebug();
    WriteDebug("CreateNativeObject: %s\n", iOperation);
    instance_t *myInstance = NULL;
    if (*iOperation == 'I' && iParamCount == 0) {
        // instance
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->buffers->audio_left_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_right_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_left_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_right_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_prev);
        myInstance->crossfade = false;
        WriteDebug("Created instance! myInstance @ %x\n", myInstance);
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
    }
    return myInstance;
}

const char *const bool_names[] = {
    "False",
    "True",
};

const char* const pitch_range_names[] = {
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "11",
    "12",
    "13",
    "14",
    "15",
    "16",
    "17",
    "18",
    "19",
    "20",
    "21",
    "22",
    "23",
    "24",
};

const char* const gate_led_names[] = {
    "Off",
    "On",
};

const char* const lfo_rate_synced_names[] = {
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/8T",
    "1/8",
    "1/16T",
    "1/16",
    "1/32T",
    "1/32",
    "1/64",
    "1/128",
};

const char* const lfo_sync_names[] = {
    "Free",
    "Gate",
    "KB",
    "Sync",
};

const char* const mw_source_names[] = {
    "Triangle",
    "Square",
    "OSC 3",
    "S+H",
    "Programmer",
};

const char* const mw_destination_names[] = {
    "Pitch",
    "OSC 2",
    "OSC 3",
    "Filter",
    "Wave",
    "Programmer",
};

const char* const mw_shaping_names[] = {
    "Filter Envelope",
    "Velocity",
    "Pressure",
    "Programmer",
};

const char* const on_source_names[] = {
    "Triangle",
    "Square",
    "OSC 3",
    "S+H",
    "Programmer",
};

const char* const on_destination_names[] = {
    "Pitch",
    "OSC 2",
    "OSC 3",
    "Filter",
    "Wave",
    "Programmer",
};

const char* const on_shaping_names[] = {
    "Filter Envelope",
    "Velocity",
    "Pressure",
    "Programmer",
};

const char* const osc1_octave_names[] = {
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};

const char* const one_two_sync_names[] = {
    "Off",
    "On",
};

const char* const osc2_octave_names[] = {
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};

const char* const osc3_octave_names[] = {
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};

const char* const three_one_fm_names[] = {
    "Off",
    "On",
};

const char* const three_kb_control_names[] = {
    "On",
    "Off",
};

const char* const three_frequency_names[] = {
    "Hi",
    "Lo",
};

const char* const osc1_on_names[] = {
    "Off",
    "On",
};

const char* const osc2_on_names[] = {
    "Off",
    "On",
};

const char* const osc3_on_names[] = {
    "Off",
    "On",
};

const char* const noise_on_names[] = {
    "Off",
    "On",
};

const char* const mode_names[] = {
    "Dual LP",
    "HP/LP",
};

const char* const mw_pgm_source_names[] = {
    "Off",
    "Constant",
    "-Constant",
    "Noise",
    "Filt Env",
    "-Filt Env",
    "S - F. Env",
    "F. Env - S",
    "Vol Env",
    "-Vol Env",
    "S - V. Env",
    "V. Env - S",
    "S+H Filt",
    "Osc 1",
    "Osc 2",
};

const char* const mw_pgm_dest_names[] = {
    "LFO Rate",
    "Resonance",
    "Spacing",
    "Pan",
    "Osc 1 Amt",
    "Osc 2 Amt",
    "Osc 3 Amt",
    "Noise Amt",
    "Master Vol",
};

const char* const mw_pgm_shaping_names[] = {
    "Off",
    "Constant",
    "PW",
    "MW",
    "Note",
    "LFO Rate",
    "Glide",
    "MW Amt",
    "On Amt",
    "On Bus",
    "1 Octave",
    "1 Wave",
    "2 Freq",
    "2 Octave",
    "2 Wave",
    "3 Freq",
    "3 Octave",
    "3 Wave",
    "Osc 1 Amt",
    "Osc 2 Amt",
    "Osc 3 Amt",
    "Noise Amt",
    "Cutoff",
    "Spacing",
    "Resonance",
    "KB Amt",
    "Filt Att",
    "Filt Dec",
    "Filt Sus",
    "Filt Rel",
    "Filt Amt",
    "Vol Att",
    "Vol Dec",
    "Vol Sus",
    "Vol Rel",
    "Master Vol",
};

const char* const on_pgm_source_names[] = {
    "Off",
    "Constant",
    "-Constant",
    "Noise",
    "Filt Env",
    "-Filt Env",
    "S - F. Env",
    "F. Env - S",
    "Vol Env",
    "-Vol Env",
    "S - V. Env",
    "V. Env - S",
    "S+H Filt",
    "Osc 1",
    "Osc 2",
};

const char* const on_pgm_dest_names[] = {
    "LFO Rate",
    "Resonance",
    "Spacing",
    "Pan",
    "Osc 1 Amt",
    "Osc 2 Amt",
    "Osc 3 Amt",
    "Noise Amt",
    "Master Vol",
};

const char* const on_pgm_shaping_names[] = {
    "Off",
    "Constant",
    "PW",
    "MW",
    "Note",
    "LFO Rate",
    "Glide",
    "MW Amt",
    "MW Bus",
    "On Amt",
    "1 Octave",
    "1 Wave",
    "2 Freq",
    "2 Octave",
    "2 Wave",
    "3 Freq",
    "3 Octave",
    "3 Wave",
    "Osc 1 Amt",
    "Osc 2 Amt",
    "Osc 3 Amt",
    "Noise Amt",
    "Cutoff",
    "Spacing",
    "Resonance",
    "KB Amt",
    "Filt Att",
    "Filt Dec",
    "Filt Sus",
    "Filt Rel",
    "Filt Amt",
    "Vol Att",
    "Vol Dec",
    "Vol Sus",
    "Vol Rel",
    "Master Vol",
};

const char* const lp_poles_names[] = {
    "1",
    "2",
    "3",
    "4",
};

const char* const hp_poles_names[] = {
    "1",
    "2",
    "3",
    "4",
};

const char* const filter_circuit_names[] = {
    "Standard",
    "HQ",
    "Bypass",
    "Drive I",
    "Drive II",
    "Drive III",
};

const char* const noise_circuit_names[] = {
    "Classic",
    "White",
    "Pink",
};

const char* const gate_names[] = {
    "Legato",
    "On",
    "Retrigger",
};

const char* const kb_mode_names[] = {
    "Last",
    "Lowest",
    "Highest",
    "Single",
};

const char* const osc2_freq_sensitivity_names[] = {
    "Normal",
    "Fine",
    "Semitones",
};

const char* const osc3_freq_sensitivity_names[] = {
    "Normal",
    "Fine",
    "Semitones",
};

const char* const glide_on_names[] = {
    "Off",
    "On",
};

const char* const release_on_names[] = {
    "Off",
    "On",
};

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    buffers_t *myBuffers = myInstance->buffers;
    dsp_t *curDSP = myInstance->dsp_cur;
    dsp_t *prevDSP = myInstance->dsp_prev;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                int velocity = (int)JBox_GetNumber(value);
                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);
                continue;
            }
            // update curData
            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance! myInstance @ %x\n", myInstance);
            }
            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                curData->master_tune = (int)JBox_GetNumber(master_tune);
                curData->master_tune_value = 440*(float)pow(2, curData->master_tune/1200.0);
                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
            }
            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
            }
            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance ID!\n");
            }
            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                float play_pos = (float)JBox_GetNumber(value);
                curDSP->transport(play_pos);
            }
            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                curData->tempo = (float)JBox_GetNumber(tempo);
                WriteDebug("Tempo: %f\n", curData->tempo);
            }
            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                curDSP->reset();
            }
            else if (myInstance->tags[pitch_range] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pitch_range = iPropertyDiffs[i].fCurrentValue;
                curData->pitch_range = (int)JBox_GetNumber(pitch_range);
                WriteDebug("Pitch Bend Range: %s\n", pitch_range_names[curData->pitch_range]);
            }
            else if (myInstance->tags[pitch_bend] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pitch_bend = iPropertyDiffs[i].fCurrentValue;
                curData->pitch_bend = (float)JBox_GetNumber(pitch_bend);
                WriteDebug("Pitch Bend: %f\n", curData->pitch_bend);
            }
            else if (myInstance->tags[mod_wheel] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mod_wheel = iPropertyDiffs[i].fCurrentValue;
                curData->mod_wheel = (float)JBox_GetNumber(mod_wheel);
                WriteDebug("Mod Wheel: %f\n", curData->mod_wheel);
            }
            else if (myInstance->tags[pressure] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pressure = iPropertyDiffs[i].fCurrentValue;
                curData->pressure = (float)JBox_GetNumber(pressure);
                WriteDebug("Pressure: %f\n", curData->pressure);
            }
            else if (myInstance->tags[sustain] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value sustain = iPropertyDiffs[i].fCurrentValue;
                curData->sustain = (float)JBox_GetNumber(sustain);
                WriteDebug("Sustain: %f\n", curData->sustain);
            }
            else if (myInstance->tags[lfo_rate_normal] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value lfo_rate_normal = iPropertyDiffs[i].fCurrentValue;
                curData->lfo_rate_normal = (float)JBox_GetNumber(lfo_rate_normal);
                WriteDebug("LFO Rate: %f\n", curData->lfo_rate_normal);
            }
            else if (myInstance->tags[lfo_rate_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value lfo_rate_synced = iPropertyDiffs[i].fCurrentValue;
                curData->lfo_rate_synced = (int)JBox_GetNumber(lfo_rate_synced);
                WriteDebug("LFO Rate Synced: %s\n", lfo_rate_synced_names[curData->lfo_rate_synced]);
            }
            else if (myInstance->tags[lfo_sync] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value lfo_sync = iPropertyDiffs[i].fCurrentValue;
                curData->lfo_sync = (int)JBox_GetNumber(lfo_sync);
                WriteDebug("LFO Sync: %s\n", lfo_sync_names[curData->lfo_sync]);
            }
            else if (myInstance->tags[fine_tune] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value fine_tune = iPropertyDiffs[i].fCurrentValue;
                curData->fine_tune = (float)JBox_GetNumber(fine_tune);
                WriteDebug("Fine Tune: %f\n", curData->fine_tune);
            }
            else if (myInstance->tags[glide_rate] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value glide_rate = iPropertyDiffs[i].fCurrentValue;
                curData->glide_rate = (float)JBox_GetNumber(glide_rate);
                WriteDebug("Glide Rate: %f\n", curData->glide_rate);
            }
            else if (myInstance->tags[mw_source] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mw_source = iPropertyDiffs[i].fCurrentValue;
                curData->mw_source = (int)JBox_GetNumber(mw_source);
                WriteDebug("Mod Wheel Source: %s\n", mw_source_names[curData->mw_source]);
            }
            else if (myInstance->tags[mw_destination] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mw_destination = iPropertyDiffs[i].fCurrentValue;
                curData->mw_destination = (int)JBox_GetNumber(mw_destination);
                WriteDebug("Mod Wheel Destination: %s\n", mw_destination_names[curData->mw_destination]);
            }
            else if (myInstance->tags[mw_shaping] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mw_shaping = iPropertyDiffs[i].fCurrentValue;
                curData->mw_shaping = (int)JBox_GetNumber(mw_shaping);
                WriteDebug("Mod Wheel Shaping: %s\n", mw_shaping_names[curData->mw_shaping]);
            }
            else if (myInstance->tags[mw_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mw_amount = iPropertyDiffs[i].fCurrentValue;
                curData->mw_amount = (float)JBox_GetNumber(mw_amount);
                WriteDebug("Mod Wheel Amount: %f\n", curData->mw_amount);
            }
            else if (myInstance->tags[on_source] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value on_source = iPropertyDiffs[i].fCurrentValue;
                curData->on_source = (int)JBox_GetNumber(on_source);
                WriteDebug("On Source: %s\n", on_source_names[curData->on_source]);
            }
            else if (myInstance->tags[on_destination] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value on_destination = iPropertyDiffs[i].fCurrentValue;
                curData->on_destination = (int)JBox_GetNumber(on_destination);
                WriteDebug("On Destination: %s\n", on_destination_names[curData->on_destination]);
            }
            else if (myInstance->tags[on_shaping] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value on_shaping = iPropertyDiffs[i].fCurrentValue;
                curData->on_shaping = (int)JBox_GetNumber(on_shaping);
                WriteDebug("On Shaping: %s\n", on_shaping_names[curData->on_shaping]);
            }
            else if (myInstance->tags[on_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value on_amount = iPropertyDiffs[i].fCurrentValue;
                curData->on_amount = (float)JBox_GetNumber(on_amount);
                WriteDebug("On Amount: %f\n", curData->on_amount);
            }
            else if (myInstance->tags[osc1_octave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_octave = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_octave = (int)JBox_GetNumber(osc1_octave);
                WriteDebug("Osc 1 Octave: %s\n", osc1_octave_names[curData->osc1_octave]);
            }
            else if (myInstance->tags[osc1_wave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_wave = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_wave = (float)JBox_GetNumber(osc1_wave);
                WriteDebug("Osc 1 Wave: %f\n", curData->osc1_wave);
            }
            else if (myInstance->tags[one_two_sync] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value one_two_sync = iPropertyDiffs[i].fCurrentValue;
                curData->one_two_sync = (int)JBox_GetNumber(one_two_sync);
                WriteDebug("Osc 1 - Osc 2 Sync: %s\n", one_two_sync_names[curData->one_two_sync]);
            }
            else if (myInstance->tags[osc2_freq_normal] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_normal = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_normal = (float)JBox_GetNumber(osc2_freq_normal);
                WriteDebug("Osc 2 Frequency: %f\n", curData->osc2_freq_normal);
            }
            else if (myInstance->tags[osc2_freq_sensitive] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_sensitive = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_sensitive = (float)JBox_GetNumber(osc2_freq_sensitive);
                WriteDebug("Osc 2 Frequency Fine: %f\n", curData->osc2_freq_sensitive);
            }
            else if (myInstance->tags[osc2_freq_semitones] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_semitones = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_semitones = (int)JBox_GetNumber(osc2_freq_semitones);
                WriteDebug("Osc 2 Frequency Semi: %d\n", curData->osc2_freq_semitones);
            }
            else if (myInstance->tags[osc2_octave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_octave = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_octave = (int)JBox_GetNumber(osc2_octave);
                WriteDebug("Osc 2 Octave: %s\n", osc2_octave_names[curData->osc2_octave]);
            }
            else if (myInstance->tags[osc2_wave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_wave = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_wave = (float)JBox_GetNumber(osc2_wave);
                WriteDebug("Osc 2 Wave: %f\n", curData->osc2_wave);
            }
            else if (myInstance->tags[osc3_freq_normal] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_freq_normal = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_freq_normal = (float)JBox_GetNumber(osc3_freq_normal);
                WriteDebug("Osc 3 Frequency: %f\n", curData->osc3_freq_normal);
            }
            else if (myInstance->tags[osc3_freq_sensitive] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_freq_sensitive = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_freq_sensitive = (float)JBox_GetNumber(osc3_freq_sensitive);
                WriteDebug("Osc 3 Frequency Fine: %f\n", curData->osc3_freq_sensitive);
            }
            else if (myInstance->tags[osc3_freq_semitones] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_freq_semitones = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_freq_semitones = (int)JBox_GetNumber(osc3_freq_semitones);
                WriteDebug("Osc 3 Frequency Semi: %d\n", curData->osc3_freq_semitones);
            }
            else if (myInstance->tags[osc3_octave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_octave = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_octave = (int)JBox_GetNumber(osc3_octave);
                WriteDebug("Osc 3 Octave: %s\n", osc3_octave_names[curData->osc3_octave]);
            }
            else if (myInstance->tags[osc3_wave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_wave = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_wave = (float)JBox_GetNumber(osc3_wave);
                WriteDebug("Osc 3 Wave: %f\n", curData->osc3_wave);
            }
            else if (myInstance->tags[three_one_fm] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value three_one_fm = iPropertyDiffs[i].fCurrentValue;
                curData->three_one_fm = (int)JBox_GetNumber(three_one_fm);
                WriteDebug("Osc 3 - Osc 1 FM: %s\n", three_one_fm_names[curData->three_one_fm]);
            }
            else if (myInstance->tags[three_kb_control] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value three_kb_control = iPropertyDiffs[i].fCurrentValue;
                curData->three_kb_control = (int)JBox_GetNumber(three_kb_control);
                WriteDebug("Osc 3 KB Control: %s\n", three_kb_control_names[curData->three_kb_control]);
            }
            else if (myInstance->tags[three_frequency] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value three_frequency = iPropertyDiffs[i].fCurrentValue;
                curData->three_frequency = (int)JBox_GetNumber(three_frequency);
                WriteDebug("Osc 3 Frequency Range: %s\n", three_frequency_names[curData->three_frequency]);
            }
            else if (myInstance->tags[osc1_mix] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_mix = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_mix = (float)JBox_GetNumber(osc1_mix);
                WriteDebug("Osc 1 Volume: %f\n", curData->osc1_mix);
            }
            else if (myInstance->tags[osc1_on] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)100;
                }
                TJBox_Value osc1_on = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_on = (int)JBox_GetNumber(osc1_on);
                WriteDebug("Osc 1 On: %s\n", osc1_on_names[curData->osc1_on]);
            }
            else if (myInstance->tags[osc2_mix] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_mix = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_mix = (float)JBox_GetNumber(osc2_mix);
                WriteDebug("Osc 2 Volume: %f\n", curData->osc2_mix);
            }
            else if (myInstance->tags[osc2_on] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)100;
                }
                TJBox_Value osc2_on = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_on = (int)JBox_GetNumber(osc2_on);
                WriteDebug("Osc 2 On: %s\n", osc2_on_names[curData->osc2_on]);
            }
            else if (myInstance->tags[osc3_mix] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_mix = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_mix = (float)JBox_GetNumber(osc3_mix);
                WriteDebug("Osc 3 Volume: %f\n", curData->osc3_mix);
            }
            else if (myInstance->tags[osc3_on] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)100;
                }
                TJBox_Value osc3_on = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_on = (int)JBox_GetNumber(osc3_on);
                WriteDebug("Osc 3 On: %s\n", osc3_on_names[curData->osc3_on]);
            }
            else if (myInstance->tags[noise_mix] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value noise_mix = iPropertyDiffs[i].fCurrentValue;
                curData->noise_mix = (float)JBox_GetNumber(noise_mix);
                WriteDebug("Noise Volume: %f\n", curData->noise_mix);
            }
            else if (myInstance->tags[noise_on] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)100;
                }
                TJBox_Value noise_on = iPropertyDiffs[i].fCurrentValue;
                curData->noise_on = (int)JBox_GetNumber(noise_on);
                WriteDebug("Noise On: %s\n", noise_on_names[curData->noise_on]);
            }
            else if (myInstance->tags[cutoff] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value cutoff = iPropertyDiffs[i].fCurrentValue;
                curData->cutoff = (float)JBox_GetNumber(cutoff);
                WriteDebug("Cutoff: %f\n", curData->cutoff);
            }
            else if (myInstance->tags[spacing] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value spacing = iPropertyDiffs[i].fCurrentValue;
                curData->spacing = (float)JBox_GetNumber(spacing);
                WriteDebug("Spacing: %f\n", curData->spacing);
            }
            else if (myInstance->tags[resonance] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value resonance = iPropertyDiffs[i].fCurrentValue;
                curData->resonance = (float)JBox_GetNumber(resonance);
                WriteDebug("Resonance: %f\n", curData->resonance);
            }
            else if (myInstance->tags[resonance_compensation] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value resonance_compensation = iPropertyDiffs[i].fCurrentValue;
                curData->resonance_compensation = (float)JBox_GetNumber(resonance_compensation);
                WriteDebug("Resonance Compensation: %f\n", curData->resonance_compensation);
            }
            else if (myInstance->tags[kb_cont_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value kb_cont_amount = iPropertyDiffs[i].fCurrentValue;
                curData->kb_cont_amount = (float)JBox_GetNumber(kb_cont_amount);
                WriteDebug("Keyboard Control Amount: %f\n", curData->kb_cont_amount);
            }
            else if (myInstance->tags[mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)50;
                }
                TJBox_Value mode = iPropertyDiffs[i].fCurrentValue;
                curData->mode = (int)JBox_GetNumber(mode);
                WriteDebug("Filter Mode: %s\n", mode_names[curData->mode]);
            }
            else if (myInstance->tags[filter_attack] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value filter_attack = iPropertyDiffs[i].fCurrentValue;
                curData->filter_attack = (float)JBox_GetNumber(filter_attack);
                WriteDebug("Filter Attack: %f\n", curData->filter_attack);
            }
            else if (myInstance->tags[filter_decay] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value filter_decay = iPropertyDiffs[i].fCurrentValue;
                curData->filter_decay = (float)JBox_GetNumber(filter_decay);
                WriteDebug("Filter Decay: %f\n", curData->filter_decay);
            }
            else if (myInstance->tags[filter_sustain] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value filter_sustain = iPropertyDiffs[i].fCurrentValue;
                curData->filter_sustain = (float)JBox_GetNumber(filter_sustain);
                WriteDebug("Filter Sustain: %f\n", curData->filter_sustain);
            }
            else if (myInstance->tags[filter_release] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value filter_release = iPropertyDiffs[i].fCurrentValue;
                curData->filter_release = (float)JBox_GetNumber(filter_release);
                WriteDebug("Filter Release: %f\n", curData->filter_release);
            }
            else if (myInstance->tags[filter_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value filter_amount = iPropertyDiffs[i].fCurrentValue;
                curData->filter_amount = (float)JBox_GetNumber(filter_amount);
                WriteDebug("Amount to Filter: %f\n", curData->filter_amount);
            }
            else if (myInstance->tags[volume_attack] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value volume_attack = iPropertyDiffs[i].fCurrentValue;
                curData->volume_attack = (float)JBox_GetNumber(volume_attack);
                WriteDebug("Volume Attack: %f\n", curData->volume_attack);
            }
            else if (myInstance->tags[volume_decay] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value volume_decay = iPropertyDiffs[i].fCurrentValue;
                curData->volume_decay = (float)JBox_GetNumber(volume_decay);
                WriteDebug("Volume Decay: %f\n", curData->volume_decay);
            }
            else if (myInstance->tags[volume_sustain] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value volume_sustain = iPropertyDiffs[i].fCurrentValue;
                curData->volume_sustain = (float)JBox_GetNumber(volume_sustain);
                WriteDebug("Volume Sustain: %f\n", curData->volume_sustain);
            }
            else if (myInstance->tags[volume_release] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value volume_release = iPropertyDiffs[i].fCurrentValue;
                curData->volume_release = (float)JBox_GetNumber(volume_release);
                WriteDebug("Volume Release: %f\n", curData->volume_release);
            }
            else if (myInstance->tags[master_volume] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_volume = iPropertyDiffs[i].fCurrentValue;
                curData->master_volume = (float)JBox_GetNumber(master_volume);
                WriteDebug("Master Volume: %f\n", curData->master_volume);
            }
            else if (myInstance->tags[mw_pgm_source] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mw_pgm_source = iPropertyDiffs[i].fCurrentValue;
                curData->mw_pgm_source = (int)JBox_GetNumber(mw_pgm_source);
                WriteDebug("MW PGM Source: %s\n", mw_pgm_source_names[curData->mw_pgm_source]);
            }
            else if (myInstance->tags[mw_pgm_dest] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mw_pgm_dest = iPropertyDiffs[i].fCurrentValue;
                curData->mw_pgm_dest = (int)JBox_GetNumber(mw_pgm_dest);
                WriteDebug("MW PGM Destination: %s\n", mw_pgm_dest_names[curData->mw_pgm_dest]);
            }
            else if (myInstance->tags[mw_pgm_shaping] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mw_pgm_shaping = iPropertyDiffs[i].fCurrentValue;
                curData->mw_pgm_shaping = (int)JBox_GetNumber(mw_pgm_shaping);
                WriteDebug("MW PGM Shaping: %s\n", mw_pgm_shaping_names[curData->mw_pgm_shaping]);
            }
            else if (myInstance->tags[on_pgm_source] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value on_pgm_source = iPropertyDiffs[i].fCurrentValue;
                curData->on_pgm_source = (int)JBox_GetNumber(on_pgm_source);
                WriteDebug("On PGM Source: %s\n", on_pgm_source_names[curData->on_pgm_source]);
            }
            else if (myInstance->tags[on_pgm_dest] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value on_pgm_dest = iPropertyDiffs[i].fCurrentValue;
                curData->on_pgm_dest = (int)JBox_GetNumber(on_pgm_dest);
                WriteDebug("On PGM Destination: %s\n", on_pgm_dest_names[curData->on_pgm_dest]);
            }
            else if (myInstance->tags[on_pgm_shaping] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value on_pgm_shaping = iPropertyDiffs[i].fCurrentValue;
                curData->on_pgm_shaping = (int)JBox_GetNumber(on_pgm_shaping);
                WriteDebug("On PGM Shaping: %s\n", on_pgm_shaping_names[curData->on_pgm_shaping]);
            }
            else if (myInstance->tags[lp_poles] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)50;
                }
                TJBox_Value lp_poles = iPropertyDiffs[i].fCurrentValue;
                curData->lp_poles = (int)JBox_GetNumber(lp_poles);
                WriteDebug("Low Pass Poles: %s\n", lp_poles_names[curData->lp_poles]);
            }
            else if (myInstance->tags[hp_poles] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)50;
                }
                TJBox_Value hp_poles = iPropertyDiffs[i].fCurrentValue;
                curData->hp_poles = (int)JBox_GetNumber(hp_poles);
                WriteDebug("High Pass Poles: %s\n", hp_poles_names[curData->hp_poles]);
            }
            else if (myInstance->tags[filter_circuit] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (float)50;
                }
                TJBox_Value filter_circuit = iPropertyDiffs[i].fCurrentValue;
                curData->filter_circuit = (int)JBox_GetNumber(filter_circuit);
                WriteDebug("Filter Circuit: %s\n", filter_circuit_names[curData->filter_circuit]);
            }
            else if (myInstance->tags[noise_circuit] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value noise_circuit = iPropertyDiffs[i].fCurrentValue;
                curData->noise_circuit = (int)JBox_GetNumber(noise_circuit);
                WriteDebug("Noise Circuit: %s\n", noise_circuit_names[curData->noise_circuit]);
            }
            else if (myInstance->tags[gate] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value gate = iPropertyDiffs[i].fCurrentValue;
                curData->gate = (int)JBox_GetNumber(gate);
                WriteDebug("Gate Source: %s\n", gate_names[curData->gate]);
            }
            else if (myInstance->tags[kb_mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value kb_mode = iPropertyDiffs[i].fCurrentValue;
                curData->kb_mode = (int)JBox_GetNumber(kb_mode);
                WriteDebug("Keyboard Mode: %s\n", kb_mode_names[curData->kb_mode]);
            }
            else if (myInstance->tags[osc2_freq_sensitivity] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_sensitivity = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_sensitivity = (int)JBox_GetNumber(osc2_freq_sensitivity);
                WriteDebug("Osc 2 Frequency Mode: %s\n", osc2_freq_sensitivity_names[curData->osc2_freq_sensitivity]);
            }
            else if (myInstance->tags[osc3_freq_sensitivity] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_freq_sensitivity = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_freq_sensitivity = (int)JBox_GetNumber(osc3_freq_sensitivity);
                WriteDebug("Osc 3 Frequency Mode: %s\n", osc3_freq_sensitivity_names[curData->osc3_freq_sensitivity]);
            }
            else if (myInstance->tags[glide_on] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value glide_on = iPropertyDiffs[i].fCurrentValue;
                curData->glide_on = JBox_GetBoolean(glide_on) != 0;
                WriteDebug("Glide On: %s\n", bool_names[curData->glide_on]);
            }
            else if (myInstance->tags[release_on] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value release_on = iPropertyDiffs[i].fCurrentValue;
                curData->release_on = JBox_GetBoolean(release_on) != 0;
                WriteDebug("Release On: %s\n", bool_names[curData->release_on]);
            }
            else if (myInstance->tags[osc1_stretch] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_stretch = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_stretch = (float)JBox_GetNumber(osc1_stretch);
                WriteDebug("Osc 1 Stretch: %f\n", curData->osc1_stretch);
            }
            else if (myInstance->tags[osc2_stretch] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_stretch = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_stretch = (float)JBox_GetNumber(osc2_stretch);
                WriteDebug("Osc 2 Stretch: %f\n", curData->osc2_stretch);
            }
            else if (myInstance->tags[osc3_stretch] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc3_stretch = iPropertyDiffs[i].fCurrentValue;
                curData->osc3_stretch = (float)JBox_GetNumber(osc3_stretch);
                WriteDebug("Osc 3 Stretch: %f\n", curData->osc3_stretch);
            }
            else if (myInstance->tags[drift_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value drift_amount = iPropertyDiffs[i].fCurrentValue;
                curData->drift_amount = (int)JBox_GetNumber(drift_amount);
                WriteDebug("Drift Amount: %d\n", curData->drift_amount);
            }
            else if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_external");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input External Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_external_buffer = value;
                    myBuffers->audio_in_external_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_external");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_external_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_external_connected = JBox_GetBoolean(audio_in_external_connected) != 0;
                    WriteDebug("Audio Input External Connected: %s\n", bool_names[curData->audio_in_external_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_buffer = value;
                    myBuffers->audio_out_left_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_buffer = value;
                    myBuffers->audio_out_right_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_connected = JBox_GetBoolean(audio_out_left_connected) != 0;
                    WriteDebug("Audio Output Left Connected: %s\n", bool_names[curData->audio_out_left_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_connected = JBox_GetBoolean(audio_out_right_connected) != 0;
                    WriteDebug("Audio Output Right Connected: %s\n", bool_names[curData->audio_out_right_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_value = (float)JBox_GetNumber(cv_in_gate_value);
                    if (curData->cv_in_gate_value > 1.0) curData->cv_in_gate_value = 1.0;
                    if (curData->cv_in_gate_value < -1.0) curData->cv_in_gate_value = -1.0;
                    WriteDebug("CV Input Gate Value: %f\n", curData->cv_in_gate_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_value = (float)JBox_GetNumber(cv_in_note_value);
                    if (curData->cv_in_note_value > 1.0) curData->cv_in_note_value = 1.0;
                    if (curData->cv_in_note_value < -1.0) curData->cv_in_note_value = -1.0;
                    WriteDebug("CV Input Note Value: %f\n", curData->cv_in_note_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_value = (float)JBox_GetNumber(cv_in_pitch_value);
                    if (curData->cv_in_pitch_value > 1.0) curData->cv_in_pitch_value = 1.0;
                    if (curData->cv_in_pitch_value < -1.0) curData->cv_in_pitch_value = -1.0;
                    WriteDebug("CV Input Pitch Value: %f\n", curData->cv_in_pitch_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_value = (float)JBox_GetNumber(cv_in_mw_value);
                    if (curData->cv_in_mw_value > 1.0) curData->cv_in_mw_value = 1.0;
                    if (curData->cv_in_mw_value < -1.0) curData->cv_in_mw_value = -1.0;
                    WriteDebug("CV Input MW Value: %f\n", curData->cv_in_mw_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pressure");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pressure_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pressure_value = (float)JBox_GetNumber(cv_in_pressure_value);
                    if (curData->cv_in_pressure_value > 1.0) curData->cv_in_pressure_value = 1.0;
                    if (curData->cv_in_pressure_value < -1.0) curData->cv_in_pressure_value = -1.0;
                    WriteDebug("CV Input Pressure Value: %f\n", curData->cv_in_pressure_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mod1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mod1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mod1_value = (float)JBox_GetNumber(cv_in_mod1_value);
                    if (curData->cv_in_mod1_value > 1.0) curData->cv_in_mod1_value = 1.0;
                    if (curData->cv_in_mod1_value < -1.0) curData->cv_in_mod1_value = -1.0;
                    WriteDebug("CV Input Mod 1 Value: %f\n", curData->cv_in_mod1_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mod2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mod2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mod2_value = (float)JBox_GetNumber(cv_in_mod2_value);
                    if (curData->cv_in_mod2_value > 1.0) curData->cv_in_mod2_value = 1.0;
                    if (curData->cv_in_mod2_value < -1.0) curData->cv_in_mod2_value = -1.0;
                    WriteDebug("CV Input Mod 2 Value: %f\n", curData->cv_in_mod2_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_cutoff");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_cutoff_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_cutoff_value = (float)JBox_GetNumber(cv_in_cutoff_value);
                    if (curData->cv_in_cutoff_value > 1.0) curData->cv_in_cutoff_value = 1.0;
                    if (curData->cv_in_cutoff_value < -1.0) curData->cv_in_cutoff_value = -1.0;
                    WriteDebug("CV Input Cutoff Value: %f\n", curData->cv_in_cutoff_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_resonance_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_resonance_value = (float)JBox_GetNumber(cv_in_resonance_value);
                    if (curData->cv_in_resonance_value > 1.0) curData->cv_in_resonance_value = 1.0;
                    if (curData->cv_in_resonance_value < -1.0) curData->cv_in_resonance_value = -1.0;
                    WriteDebug("CV Input Resonance Value: %f\n", curData->cv_in_resonance_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_rate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_rate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_rate_value = (float)JBox_GetNumber(cv_in_lfo_rate_value);
                    if (curData->cv_in_lfo_rate_value > 1.0) curData->cv_in_lfo_rate_value = 1.0;
                    if (curData->cv_in_lfo_rate_value < -1.0) curData->cv_in_lfo_rate_value = -1.0;
                    WriteDebug("CV Input LFO Rate Value: %f\n", curData->cv_in_lfo_rate_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_sync");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_sync_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_sync_value = (float)JBox_GetNumber(cv_in_lfo_sync_value);
                    if (curData->cv_in_lfo_sync_value > 1.0) curData->cv_in_lfo_sync_value = 1.0;
                    if (curData->cv_in_lfo_sync_value < -1.0) curData->cv_in_lfo_sync_value = -1.0;
                    WriteDebug("CV Input LFO Sync Value: %f\n", curData->cv_in_lfo_sync_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_s_h_src");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_s_h_src_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_s_h_src_value = (float)JBox_GetNumber(cv_in_lfo_s_h_src_value);
                    if (curData->cv_in_lfo_s_h_src_value > 1.0) curData->cv_in_lfo_s_h_src_value = 1.0;
                    if (curData->cv_in_lfo_s_h_src_value < -1.0) curData->cv_in_lfo_s_h_src_value = -1.0;
                    WriteDebug("CV Input LFO S+H Source Value: %f\n", curData->cv_in_lfo_s_h_src_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_s_h_trig");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_s_h_trig_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_s_h_trig_value = (float)JBox_GetNumber(cv_in_lfo_s_h_trig_value);
                    if (curData->cv_in_lfo_s_h_trig_value > 1.0) curData->cv_in_lfo_s_h_trig_value = 1.0;
                    if (curData->cv_in_lfo_s_h_trig_value < -1.0) curData->cv_in_lfo_s_h_trig_value = -1.0;
                    WriteDebug("CV Input LFO S+H Trigger Value: %f\n", curData->cv_in_lfo_s_h_trig_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_wave");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_wave_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_wave_value = (float)JBox_GetNumber(cv_in_osc1_wave_value);
                    if (curData->cv_in_osc1_wave_value > 1.0) curData->cv_in_osc1_wave_value = 1.0;
                    if (curData->cv_in_osc1_wave_value < -1.0) curData->cv_in_osc1_wave_value = -1.0;
                    WriteDebug("CV Input OSC 1 Wave Value: %f\n", curData->cv_in_osc1_wave_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_wave");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_wave_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_wave_value = (float)JBox_GetNumber(cv_in_osc2_wave_value);
                    if (curData->cv_in_osc2_wave_value > 1.0) curData->cv_in_osc2_wave_value = 1.0;
                    if (curData->cv_in_osc2_wave_value < -1.0) curData->cv_in_osc2_wave_value = -1.0;
                    WriteDebug("CV Input OSC 2 Wave Value: %f\n", curData->cv_in_osc2_wave_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_wave");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_wave_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_wave_value = (float)JBox_GetNumber(cv_in_osc3_wave_value);
                    if (curData->cv_in_osc3_wave_value > 1.0) curData->cv_in_osc3_wave_value = 1.0;
                    if (curData->cv_in_osc3_wave_value < -1.0) curData->cv_in_osc3_wave_value = -1.0;
                    WriteDebug("CV Input OSC 3 Wave Value: %f\n", curData->cv_in_osc3_wave_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_rel_on");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_rel_on_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_rel_on_value = (float)JBox_GetNumber(cv_in_rel_on_value);
                    if (curData->cv_in_rel_on_value > 1.0) curData->cv_in_rel_on_value = 1.0;
                    if (curData->cv_in_rel_on_value < -1.0) curData->cv_in_rel_on_value = -1.0;
                    WriteDebug("CV Input Release On Value: %f\n", curData->cv_in_rel_on_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_env_rate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_env_rate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_env_rate_value = (float)JBox_GetNumber(cv_in_env_rate_value);
                    if (curData->cv_in_env_rate_value > 1.0) curData->cv_in_env_rate_value = 1.0;
                    if (curData->cv_in_env_rate_value < -1.0) curData->cv_in_env_rate_value = -1.0;
                    WriteDebug("CV Input Envelope Rate Value: %f\n", curData->cv_in_env_rate_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pan_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pan_value = (float)JBox_GetNumber(cv_in_pan_value);
                    if (curData->cv_in_pan_value > 1.0) curData->cv_in_pan_value = 1.0;
                    if (curData->cv_in_pan_value < -1.0) curData->cv_in_pan_value = -1.0;
                    WriteDebug("CV Input Pan Value: %f\n", curData->cv_in_pan_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_vol");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_vol_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_vol_value = (float)JBox_GetNumber(cv_in_vol_value);
                    if (curData->cv_in_vol_value > 1.0) curData->cv_in_vol_value = 1.0;
                    if (curData->cv_in_vol_value < -1.0) curData->cv_in_vol_value = -1.0;
                    WriteDebug("CV Input Master Volume Value: %f\n", curData->cv_in_vol_value);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sustain");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sustain_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sustain_value = (float)JBox_GetNumber(cv_in_sustain_value);
                    if (curData->cv_in_sustain_value > 1.0) curData->cv_in_sustain_value = 1.0;
                    if (curData->cv_in_sustain_value < -1.0) curData->cv_in_sustain_value = -1.0;
                    WriteDebug("CV Input Sustain Value: %f\n", curData->cv_in_sustain_value);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_connected = JBox_GetBoolean(cv_in_gate_connected) != 0;
                    WriteDebug("CV Input Gate Connected: %s\n", bool_names[curData->cv_in_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_connected = JBox_GetBoolean(cv_in_note_connected) != 0;
                    WriteDebug("CV Input Note Connected: %s\n", bool_names[curData->cv_in_note_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_connected = JBox_GetBoolean(cv_in_pitch_connected) != 0;
                    WriteDebug("CV Input Pitch Connected: %s\n", bool_names[curData->cv_in_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_connected = JBox_GetBoolean(cv_in_mw_connected) != 0;
                    WriteDebug("CV Input MW Connected: %s\n", bool_names[curData->cv_in_mw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pressure");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pressure_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pressure_connected = JBox_GetBoolean(cv_in_pressure_connected) != 0;
                    WriteDebug("CV Input Pressure Connected: %s\n", bool_names[curData->cv_in_pressure_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mod1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mod1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mod1_connected = JBox_GetBoolean(cv_in_mod1_connected) != 0;
                    WriteDebug("CV Input Mod 1 Connected: %s\n", bool_names[curData->cv_in_mod1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mod2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mod2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mod2_connected = JBox_GetBoolean(cv_in_mod2_connected) != 0;
                    WriteDebug("CV Input Mod 2 Connected: %s\n", bool_names[curData->cv_in_mod2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_cutoff");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_cutoff_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_cutoff_connected = JBox_GetBoolean(cv_in_cutoff_connected) != 0;
                    WriteDebug("CV Input Cutoff Connected: %s\n", bool_names[curData->cv_in_cutoff_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_resonance_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_resonance_connected = JBox_GetBoolean(cv_in_resonance_connected) != 0;
                    WriteDebug("CV Input Resonance Connected: %s\n", bool_names[curData->cv_in_resonance_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_rate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_rate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_rate_connected = JBox_GetBoolean(cv_in_lfo_rate_connected) != 0;
                    WriteDebug("CV Input LFO Rate Connected: %s\n", bool_names[curData->cv_in_lfo_rate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_sync");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_sync_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_sync_connected = JBox_GetBoolean(cv_in_lfo_sync_connected) != 0;
                    WriteDebug("CV Input LFO Sync Connected: %s\n", bool_names[curData->cv_in_lfo_sync_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_s_h_src");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_s_h_src_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_s_h_src_connected = JBox_GetBoolean(cv_in_lfo_s_h_src_connected) != 0;
                    WriteDebug("CV Input LFO S+H Source Connected: %s\n", bool_names[curData->cv_in_lfo_s_h_src_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_lfo_s_h_trig");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_lfo_s_h_trig_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_lfo_s_h_trig_connected = JBox_GetBoolean(cv_in_lfo_s_h_trig_connected) != 0;
                    WriteDebug("CV Input LFO S+H Trigger Connected: %s\n", bool_names[curData->cv_in_lfo_s_h_trig_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_wave");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_wave_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_wave_connected = JBox_GetBoolean(cv_in_osc1_wave_connected) != 0;
                    WriteDebug("CV Input OSC 1 Wave Connected: %s\n", bool_names[curData->cv_in_osc1_wave_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_wave");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_wave_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_wave_connected = JBox_GetBoolean(cv_in_osc2_wave_connected) != 0;
                    WriteDebug("CV Input OSC 2 Wave Connected: %s\n", bool_names[curData->cv_in_osc2_wave_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_wave");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_wave_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_wave_connected = JBox_GetBoolean(cv_in_osc3_wave_connected) != 0;
                    WriteDebug("CV Input OSC 3 Wave Connected: %s\n", bool_names[curData->cv_in_osc3_wave_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_rel_on");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_rel_on_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_rel_on_connected = JBox_GetBoolean(cv_in_rel_on_connected) != 0;
                    WriteDebug("CV Input Release On Connected: %s\n", bool_names[curData->cv_in_rel_on_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_env_rate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_env_rate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_env_rate_connected = JBox_GetBoolean(cv_in_env_rate_connected) != 0;
                    WriteDebug("CV Input Envelope Rate Connected: %s\n", bool_names[curData->cv_in_env_rate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pan_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pan_connected = JBox_GetBoolean(cv_in_pan_connected) != 0;
                    WriteDebug("CV Input Pan Connected: %s\n", bool_names[curData->cv_in_pan_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_vol");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_vol_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_vol_connected = JBox_GetBoolean(cv_in_vol_connected) != 0;
                    WriteDebug("CV Input Master Volume Connected: %s\n", bool_names[curData->cv_in_vol_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sustain");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sustain_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sustain_connected = JBox_GetBoolean(cv_in_sustain_connected) != 0;
                    WriteDebug("CV Input Sustain Connected: %s\n", bool_names[curData->cv_in_sustain_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_bus");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output MW Bus Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_on_bus");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output On Bus Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Tri Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_square");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Square Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output S+H Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h_filt");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output S+H Filtered Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_filt_env");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Filter Envelope Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_vol_env");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Volume Envelope Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Sustain Value!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_connected = JBox_GetBoolean(cv_out_gate_connected) != 0;
                    WriteDebug("CV Output Gate Connected: %s\n", bool_names[curData->cv_out_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_connected = JBox_GetBoolean(cv_out_note_connected) != 0;
                    WriteDebug("CV Output Note Connected: %s\n", bool_names[curData->cv_out_note_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_connected = JBox_GetBoolean(cv_out_pitch_connected) != 0;
                    WriteDebug("CV Output Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_connected = JBox_GetBoolean(cv_out_mw_connected) != 0;
                    WriteDebug("CV Output MW Connected: %s\n", bool_names[curData->cv_out_mw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_connected = JBox_GetBoolean(cv_out_pressure_connected) != 0;
                    WriteDebug("CV Output Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_bus");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_bus_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_bus_connected = JBox_GetBoolean(cv_out_mw_bus_connected) != 0;
                    WriteDebug("CV Output MW Bus Connected: %s\n", bool_names[curData->cv_out_mw_bus_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_on_bus");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_on_bus_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_on_bus_connected = JBox_GetBoolean(cv_out_on_bus_connected) != 0;
                    WriteDebug("CV Output On Bus Connected: %s\n", bool_names[curData->cv_out_on_bus_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_tri_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_tri_connected = JBox_GetBoolean(cv_out_tri_connected) != 0;
                    WriteDebug("CV Output Tri Connected: %s\n", bool_names[curData->cv_out_tri_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_square");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_square_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_square_connected = JBox_GetBoolean(cv_out_square_connected) != 0;
                    WriteDebug("CV Output Square Connected: %s\n", bool_names[curData->cv_out_square_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_s_h_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_s_h_connected = JBox_GetBoolean(cv_out_s_h_connected) != 0;
                    WriteDebug("CV Output S+H Connected: %s\n", bool_names[curData->cv_out_s_h_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h_filt");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_s_h_filt_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_s_h_filt_connected = JBox_GetBoolean(cv_out_s_h_filt_connected) != 0;
                    WriteDebug("CV Output S+H Filtered Connected: %s\n", bool_names[curData->cv_out_s_h_filt_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_filt_env");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_filt_env_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_filt_env_connected = JBox_GetBoolean(cv_out_filt_env_connected) != 0;
                    WriteDebug("CV Output Filter Envelope Connected: %s\n", bool_names[curData->cv_out_filt_env_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_vol_env");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_vol_env_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_vol_env_connected = JBox_GetBoolean(cv_out_vol_env_connected) != 0;
                    WriteDebug("CV Output Volume Envelope Connected: %s\n", bool_names[curData->cv_out_vol_env_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_connected = JBox_GetBoolean(cv_out_sustain_connected) != 0;
                    WriteDebug("CV Output Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_bus");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output MW Bus DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_on_bus");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output On Bus DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Tri DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_square");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Square DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output S+H DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h_filt");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output S+H Filtered DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_filt_env");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Filter Envelope DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_vol_env");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Volume Envelope DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Sustain DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
    }
    curData->pitch_bend_with_cv = curData->pitch_bend;
    curData->mod_wheel_with_cv = curData->mod_wheel;
    curData->pressure_with_cv = curData->pressure;
    curData->cutoff_with_cv = curData->cutoff;
    curData->resonance_with_cv = curData->resonance;
    curData->lfo_rate_normal_with_cv = curData->lfo_rate_normal;
    curData->osc1_wave_with_cv = curData->osc1_wave;
    curData->osc2_wave_with_cv = curData->osc2_wave;
    curData->osc3_wave_with_cv = curData->osc3_wave;
    curData->filter_attack_with_cv = curData->filter_attack;
    curData->filter_decay_with_cv = curData->filter_decay;
    curData->filter_release_with_cv = curData->filter_release;
    curData->volume_attack_with_cv = curData->volume_attack;
    curData->volume_decay_with_cv = curData->volume_decay;
    curData->volume_release_with_cv = curData->volume_release;
    curData->master_volume_with_cv = curData->master_volume;
    curData->sustain_with_cv = curData->sustain;
    // Apply CV In
    if (curData->cv_in_pitch_connected) {
        if (curData->cv_in_pitch_value > 0) {
            curData->pitch_bend_with_cv += curData->cv_in_pitch_value*(1 - curData->pitch_bend_with_cv);
        }
        else {
            curData->pitch_bend_with_cv += curData->cv_in_pitch_value*curData->pitch_bend_with_cv;
        }
    }
    if (curData->cv_in_mw_connected) {
        if (curData->cv_in_mw_value > 0) {
            curData->mod_wheel_with_cv += curData->cv_in_mw_value*(1 - curData->mod_wheel_with_cv);
        }
        else {
            curData->mod_wheel_with_cv += curData->cv_in_mw_value*curData->mod_wheel_with_cv;
        }
    }
    if (curData->cv_in_pressure_connected) {
        if (curData->cv_in_pressure_value > 0) {
            curData->pressure_with_cv += curData->cv_in_pressure_value*(1 - curData->pressure_with_cv);
        }
        else {
            curData->pressure_with_cv += curData->cv_in_pressure_value*curData->pressure_with_cv;
        }
    }
    if (curData->cv_in_cutoff_connected) {
        if (curData->cv_in_cutoff_value > 0) {
            curData->cutoff_with_cv += curData->cv_in_cutoff_value*(1 - curData->cutoff_with_cv);
        }
        else {
            curData->cutoff_with_cv += curData->cv_in_cutoff_value*curData->cutoff_with_cv;
        }
    }
    if (curData->cv_in_resonance_connected) {
        if (curData->cv_in_resonance_value > 0) {
            curData->resonance_with_cv += curData->cv_in_resonance_value*(1 - curData->resonance_with_cv);
        }
        else {
            curData->resonance_with_cv += curData->cv_in_resonance_value*curData->resonance_with_cv;
        }
    }
    if (curData->cv_in_lfo_rate_connected) {
        if (curData->cv_in_lfo_rate_value > 0) {
            curData->lfo_rate_normal_with_cv += curData->cv_in_lfo_rate_value*(1 - curData->lfo_rate_normal_with_cv);
        }
        else {
            curData->lfo_rate_normal_with_cv += curData->cv_in_lfo_rate_value*curData->lfo_rate_normal_with_cv;
        }
    }
    if (curData->cv_in_osc1_wave_connected) {
        if (curData->cv_in_osc1_wave_value > 0) {
            curData->osc1_wave_with_cv += curData->cv_in_osc1_wave_value*(1 - curData->osc1_wave_with_cv);
        }
        else {
            curData->osc1_wave_with_cv += curData->cv_in_osc1_wave_value*curData->osc1_wave_with_cv;
        }
    }
    if (curData->cv_in_osc2_wave_connected) {
        if (curData->cv_in_osc2_wave_value > 0) {
            curData->osc2_wave_with_cv += curData->cv_in_osc2_wave_value*(1 - curData->osc2_wave_with_cv);
        }
        else {
            curData->osc2_wave_with_cv += curData->cv_in_osc2_wave_value*curData->osc2_wave_with_cv;
        }
    }
    if (curData->cv_in_osc3_wave_connected) {
        if (curData->cv_in_osc3_wave_value > 0) {
            curData->osc3_wave_with_cv += curData->cv_in_osc3_wave_value*(1 - curData->osc3_wave_with_cv);
        }
        else {
            curData->osc3_wave_with_cv += curData->cv_in_osc3_wave_value*curData->osc3_wave_with_cv;
        }
    }
    if (curData->cv_in_env_rate_connected) {
        if (curData->cv_in_env_rate_value > 0) {
            curData->filter_attack_with_cv += curData->cv_in_env_rate_value*(1 - curData->filter_attack_with_cv);
        }
        else {
            curData->filter_attack_with_cv += curData->cv_in_env_rate_value*curData->filter_attack_with_cv;
        }
    }
    if (curData->cv_in_env_rate_connected) {
        if (curData->cv_in_env_rate_value > 0) {
            curData->filter_decay_with_cv += curData->cv_in_env_rate_value*(1 - curData->filter_decay_with_cv);
        }
        else {
            curData->filter_decay_with_cv += curData->cv_in_env_rate_value*curData->filter_decay_with_cv;
        }
    }
    if (curData->cv_in_env_rate_connected) {
        if (curData->cv_in_env_rate_value > 0) {
            curData->filter_release_with_cv += curData->cv_in_env_rate_value*(1 - curData->filter_release_with_cv);
        }
        else {
            curData->filter_release_with_cv += curData->cv_in_env_rate_value*curData->filter_release_with_cv;
        }
    }
    if (curData->cv_in_env_rate_connected) {
        if (curData->cv_in_env_rate_value > 0) {
            curData->volume_attack_with_cv += curData->cv_in_env_rate_value*(1 - curData->volume_attack_with_cv);
        }
        else {
            curData->volume_attack_with_cv += curData->cv_in_env_rate_value*curData->volume_attack_with_cv;
        }
    }
    if (curData->cv_in_env_rate_connected) {
        if (curData->cv_in_env_rate_value > 0) {
            curData->volume_decay_with_cv += curData->cv_in_env_rate_value*(1 - curData->volume_decay_with_cv);
        }
        else {
            curData->volume_decay_with_cv += curData->cv_in_env_rate_value*curData->volume_decay_with_cv;
        }
    }
    if (curData->cv_in_env_rate_connected) {
        if (curData->cv_in_env_rate_value > 0) {
            curData->volume_release_with_cv += curData->cv_in_env_rate_value*(1 - curData->volume_release_with_cv);
        }
        else {
            curData->volume_release_with_cv += curData->cv_in_env_rate_value*curData->volume_release_with_cv;
        }
    }
    if (curData->cv_in_vol_connected) {
        if (curData->cv_in_vol_value > 0) {
            curData->master_volume_with_cv += curData->cv_in_vol_value*(1 - curData->master_volume_with_cv);
        }
        else {
            curData->master_volume_with_cv += curData->cv_in_vol_value*curData->master_volume_with_cv;
        }
    }
    if (curData->cv_in_sustain_connected) {
        if (curData->cv_in_sustain_value > 0) {
            curData->sustain_with_cv += curData->cv_in_sustain_value*(1 - curData->sustain_with_cv);
        }
        else {
            curData->sustain_with_cv += curData->cv_in_sustain_value*curData->sustain_with_cv;
        }
    }
    // Unfiltered Values
    curData->fine_tune_value = (float)(-3 + 6*curData->fine_tune);
    curData->glide_rate_value = (float)(0 + 10*curData->glide_rate);
    curData->osc2_freq_semitones_value = (float)(curData->osc2_freq_semitones);
    curData->osc3_freq_semitones_value = (float)(curData->osc3_freq_semitones);
    curData->resonance_compensation_value = (float)(0 + 10*curData->resonance_compensation);
    curData->osc1_stretch_value = (float)((float)0.98 + (float)0.04*curData->osc1_stretch);
    curData->osc2_stretch_value = (float)((float)0.98 + (float)0.04*curData->osc2_stretch);
    curData->osc3_stretch_value = (float)((float)0.98 + (float)0.04*curData->osc3_stretch);
    curData->drift_amount_value = (float)(curData->drift_amount);
    // Get Buffer Data
    if (curData->audio_in_external_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_external_buffer, 0, myBuffers->audio_in_external_sample_count, (TJBox_AudioSample *)myBuffers->audio_left_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_external_buffer, 0, myBuffers->audio_in_external_sample_count, (TJBox_AudioSample *)myBuffers->audio_left_samples_prev);
        }
    }
    // DSP Processing
    TJBox_AudioSample *in_samples[] = {myBuffers->audio_left_samples, myBuffers->audio_right_samples};
    TJBox_AudioSample *out_samples[] = {myBuffers->audio_left_samples, myBuffers->audio_right_samples};
    curDSP->process(in_samples, out_samples, BATCH_SIZE);
    if (myInstance->crossfade) {
        // cross fade
        TJBox_AudioSample *in_samples_prev[] = {myBuffers->audio_left_samples_prev, myBuffers->audio_right_samples_prev};
        TJBox_AudioSample *out_samples_prev[] = {myBuffers->audio_left_samples_prev, myBuffers->audio_right_samples_prev};
        prevDSP->process(in_samples_prev, out_samples_prev, BATCH_SIZE);
        for (int i = 0; i < BATCH_SIZE; i++) {
            float cross_fader = (float)myInstance->crossfade_counter/curData->system_sample_rate;
            myBuffers->audio_left_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_left_samples[i] + (1.0-cross_fader)*myBuffers->audio_left_samples_prev[i]);
            myBuffers->audio_right_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_right_samples[i] + (1.0-cross_fader)*myBuffers->audio_right_samples_prev[i]);
            if (myInstance->crossfade_counter < curData->system_sample_rate) {
                myInstance->crossfade_counter += myInstance->crossfade_increment;
            }
        }
        if (myInstance->crossfade_counter >= curData->system_sample_rate) {
            myInstance->crossfade = false;
        }
    }
    // Silence Detection
    bool silent;
    silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_sample_count; i++) {
        if (myBuffers->audio_left_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_left_samples[i] > kJBox_SilentThreshold) {
            silent = false;
            break;
        }
    }
    if (!silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_buffer, 0, myBuffers->audio_out_left_sample_count, (TJBox_AudioSample *)myBuffers->audio_left_samples);
    }
    silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_sample_count; i++) {
        if (myBuffers->audio_right_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_right_samples[i] > kJBox_SilentThreshold) {
            silent = false;
            break;
        }
    }
    if (!silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_buffer, 0, myBuffers->audio_out_right_sample_count, (TJBox_AudioSample *)myBuffers->audio_right_samples);
    }
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->gate_led != prevOutputs->gate_led) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        WriteDebug("Gate LED: %d\n", curOutputs->gate_led);
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[gate_led], curOutputs->gate_led);
        outDiff = true;
    }
    if (curOutputs->rate_led != prevOutputs->rate_led) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        WriteDebug("Rate LED: %d\n", curOutputs->rate_led);
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[rate_led], curOutputs->rate_led);
        outDiff = true;
    }
    if (curOutputs->external_led != prevOutputs->external_led) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        WriteDebug("External LED: %d\n", curOutputs->external_led);
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[external_led], curOutputs->external_led);
        outDiff = true;
    }
    // Write CV Output
    if (curData->cv_out_gate_connected) {
        if (curOutputs->cv_out_gate != prevOutputs->cv_out_gate) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate");
            WriteDebug("CV Output Gate: %f\n", curOutputs->cv_out_gate);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_connected) {
        if (curOutputs->cv_out_note != prevOutputs->cv_out_note) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note");
            WriteDebug("CV Output Note: %f\n", curOutputs->cv_out_note);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note);
            outDiff = true;
        }
    }
    if (curData->cv_out_pitch_connected) {
        if (curOutputs->cv_out_pitch != prevOutputs->cv_out_pitch) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch");
            WriteDebug("CV Output Pitch: %f\n", curOutputs->cv_out_pitch);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch);
            outDiff = true;
        }
    }
    if (curData->cv_out_mw_connected) {
        if (curOutputs->cv_out_mw != prevOutputs->cv_out_mw) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw");
            WriteDebug("CV Output MW: %f\n", curOutputs->cv_out_mw);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw);
            outDiff = true;
        }
    }
    if (curData->cv_out_pressure_connected) {
        if (curOutputs->cv_out_pressure != prevOutputs->cv_out_pressure) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure");
            WriteDebug("CV Output Pressure: %f\n", curOutputs->cv_out_pressure);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure);
            outDiff = true;
        }
    }
    if (curData->cv_out_mw_bus_connected) {
        if (curOutputs->cv_out_mw_bus != prevOutputs->cv_out_mw_bus) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_bus");
            WriteDebug("CV Output MW Bus: %f\n", curOutputs->cv_out_mw_bus);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_bus);
            outDiff = true;
        }
    }
    if (curData->cv_out_on_bus_connected) {
        if (curOutputs->cv_out_on_bus != prevOutputs->cv_out_on_bus) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_on_bus");
            WriteDebug("CV Output On Bus: %f\n", curOutputs->cv_out_on_bus);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_on_bus);
            outDiff = true;
        }
    }
    if (curData->cv_out_tri_connected) {
        if (curOutputs->cv_out_tri != prevOutputs->cv_out_tri) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_tri");
            WriteDebug("CV Output Tri: %f\n", curOutputs->cv_out_tri);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_tri);
            outDiff = true;
        }
    }
    if (curData->cv_out_square_connected) {
        if (curOutputs->cv_out_square != prevOutputs->cv_out_square) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_square");
            WriteDebug("CV Output Square: %f\n", curOutputs->cv_out_square);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_square);
            outDiff = true;
        }
    }
    if (curData->cv_out_s_h_connected) {
        if (curOutputs->cv_out_s_h != prevOutputs->cv_out_s_h) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h");
            WriteDebug("CV Output S+H: %f\n", curOutputs->cv_out_s_h);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_s_h);
            outDiff = true;
        }
    }
    if (curData->cv_out_s_h_filt_connected) {
        if (curOutputs->cv_out_s_h_filt != prevOutputs->cv_out_s_h_filt) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_s_h_filt");
            WriteDebug("CV Output S+H Filtered: %f\n", curOutputs->cv_out_s_h_filt);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_s_h_filt);
            outDiff = true;
        }
    }
    if (curData->cv_out_filt_env_connected) {
        if (curOutputs->cv_out_filt_env != prevOutputs->cv_out_filt_env) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_filt_env");
            WriteDebug("CV Output Filter Envelope: %f\n", curOutputs->cv_out_filt_env);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_filt_env);
            outDiff = true;
        }
    }
    if (curData->cv_out_vol_env_connected) {
        if (curOutputs->cv_out_vol_env != prevOutputs->cv_out_vol_env) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_vol_env");
            WriteDebug("CV Output Volume Envelope: %f\n", curOutputs->cv_out_vol_env);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_vol_env);
            outDiff = true;
        }
    }
    if (curData->cv_out_sustain_connected) {
        if (curOutputs->cv_out_sustain != prevOutputs->cv_out_sustain) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain");
            WriteDebug("CV Output Sustain: %f\n", curOutputs->cv_out_sustain);
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain);
            outDiff = true;
        }
    }
    if (outDiff) {
        // Swap Outputs
        outputs_t *swapOutputs = prevOutputs;
        prevOutputs = curOutputs;
        curOutputs = swapOutputs;
        // Initialize
        curOutputs->copy(prevOutputs);
    }
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
    myInstance->dsp_prev = prevDSP;
}


