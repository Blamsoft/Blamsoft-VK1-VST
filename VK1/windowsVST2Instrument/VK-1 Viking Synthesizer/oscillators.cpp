#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "kiss_fftr.h"
#include "JukeboxTypes.h"
#include "simd.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"
#include "oscillator_table.h"
#include "wavetables.h"
#include "circular_simd.h"
#include "oversample_simd.h"
#include "oscillators.h"

oscillators_t::oscillators_t(data_t const *const properties_init, outputs_t *const outputs_init, wavetables_t *wavetables_init, int voice_init) : wavetables(wavetables_init), properties(properties_init), outputs(outputs_init), voice(voice_init) {
    cross_fade_counter = 0;
    my_rand = new my_rand_t();
    x[OSC1] = (TJBox_Float32)my_rand->tick();
    x[OSC2] = (TJBox_Float32)my_rand->tick();
    x[OSC3] = (TJBox_Float32)my_rand->tick();
    frequencies = ones;
    frequencies_offsets = zeros;
    frequencies_with_sync = ones;
    frequencies_filtered = ones;
    force_update = true;
    // previous
    sync_prev = zeros;
    sync_x_prev = zeros;
    output = zeros;
    output_prev = zeros;
    my_counter = 0;
    osc1_freq = 440;
    osc1_wave_filtered = 0;
    osc2_freq = 440;
    osc2_wave_filtered = 0;
    osc3_freq = 440;
    osc3_wave_filtered = 0;
    oversampler = new oversample_simd_t();
    calc_samples = new circular_buffer_simd_t();
    out_samples = new circular_buffer_simd_t();
}

oscillators_t::~oscillators_t() {
    delete my_rand;
    delete oversampler;
    delete calc_samples;
    delete out_samples;;
}

