#define OSC_UPDATE_DIVIDER 64

#define OSC1 0
#define OSC2 1
#define OSC3 2

#define my_fmax(a, b) (((a) > (b)) ? (a) : (b))
#define my_fmin(a, b) (((a) < (b)) ? (a) : (b))
#define midi_to_freq_sr(midi_num) (properties->master_tune_value*fastpow2((midi_num-69.0f)/12.0f)/INTERNAL_SAMPLE_RATE)
#define my_sign(a) (((a) > 0) ? (1) : (-1))

// code.google.com/p/fastapprox/source/browse/trunk/fastapprox
static inline float fastpow2(float p) {
    float offset = (p < 0) ? 1.0f : 0.0f;
    float clipp = (p < -126) ? -126.0f : p;
    int w = (int)clipp;
    float z = clipp - w + offset;
    union { unsigned int i; float f; } v = { (unsigned int) ( (1 << 23) * (clipp + 121.2740575f + 27.7280233f / (4.84252568f - z) - 1.49012907f * z) ) };
    return v.f;
}

//#import <Foundation/Foundation.h>

class oscillators_t {
private:
    // data
    my_rand_t *my_rand;
    bool linear_fm_used;
    bool frequency_modulation_lf;
    float4x32 output;
    float4x32 output_prev;
    oversample_simd_t *oversampler;
    circular_buffer_simd_t *calc_samples;
    circular_buffer_simd_t *out_samples;
    int cross_fade_counter;
	class wavetables_t *wavetables;
    float4x32 x;
    float4x32 frequencies;
    float4x32 frequencies_offsets;
    float4x32 frequencies_with_sync;
    float4x32 frequencies_filtered;
    float4x32 sync_prev;
    float4x32 sync_x_prev;
    int my_counter;
    // functions
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// data
    TJBox_Float32 osc1_freq;
    TJBox_Float32 osc1_wave_filtered;
    TJBox_Float32 osc2_freq;
    TJBox_Float32 osc2_wave_filtered;
    TJBox_Float32 osc3_freq;
    TJBox_Float32 osc3_wave_filtered;
	bool force_update;
    int voice;
	// Public Interface
	oscillators_t(data_t const *const properties_init, outputs_t *const outputs_init, wavetables_t *wavetables_init, int voice_init);
    ~oscillators_t();
    
    inline float4x32 tick(void) {
        if (my_counter % OSC_UPDATE_DIVIDER == 0 || force_update) {
            my_counter = 0;
            // slow rate
            
            // Position, Mods
            int positions[NUM_OSCILLATORS];
            int mod1_selects[NUM_OSCILLATORS];
            int mod1_amts[NUM_OSCILLATORS];
            positions[OSC1] = (int)(255*osc1_wave_filtered + 0.5f);
            positions[OSC2] = (int)(255*osc2_wave_filtered + 0.5f);
            positions[OSC3] = (int)(255*osc3_wave_filtered + 0.5f);
            mod1_selects[OSC1] = MOD_SELECT_OFF;
            mod1_selects[OSC2] = MOD_SELECT_OFF;
            mod1_selects[OSC3] = MOD_SELECT_OFF;
            mod1_amts[OSC1] = 0;
            mod1_amts[OSC2] = 0;
            mod1_amts[OSC3] = 0;
            if (properties->one_two_sync && frequencies[OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                mod1_selects[OSC2] = MOD_SELECT_HARD_SYNC;
                TJBox_Float32 osc1_frequency = frequencies[OSC1];
                if (properties->three_one_fm) {
                    TJBox_Float32 osc1_frequency_room_above = (TJBox_Float32)my_fmax(20000.0f/INTERNAL_SAMPLE_RATE - osc1_frequency, 0.0);
                    TJBox_Float32 osc1_frequency_room_below = (TJBox_Float32)my_fmax(osc1_frequency - 8.0f/INTERNAL_SAMPLE_RATE, 0.0);
                    TJBox_Float32 osc1_frequency_room = my_fmin(my_fmin(osc1_frequency_room_above, osc1_frequency_room_below), osc1_frequency);
                    TJBox_Float32 limiting_ratio = osc1_frequency_room/osc1_frequency;
                    TJBox_Float32 output_for_fm = limiting_ratio*output[OSC3];
                    osc1_frequency += 0.6f*osc1_frequency*output_for_fm; // No DC causes output to not be within -1 and 1
                }
                mod1_amts[OSC2] = (int)(0.125*MOD_AMT_MAX*frequencies[OSC2]/osc1_frequency + 0.5f);
            }
            
            bool cross_fade = wavetables->load_waveforms(voice, frequencies_with_sync, positions, mod1_selects, mod1_amts);
            if (cross_fade && !force_update) {
                //NSLog(@"BlamVST: cross fade! positions = %d, %d, %d mod1_amt = %d, %d, %d mod2_amt = %d, %d, %d\n", positions[VK_1_WAVE][OSC1], positions[VK_1_WAVE][OSC2], positions[VK_1_WAVE][OSC3], mod1_amts[VK_1_WAVE][OSC1], mod1_amts[VK_1_WAVE][OSC2], mod1_amts[VK_1_WAVE][OSC3], mod2_amts[VK_1_WAVE][OSC1], mod2_amts[VK_1_WAVE][OSC2], mod2_amts[VK_1_WAVE][OSC3]);
                cross_fade_counter = 0;
            }
        }
        my_counter++;

        int oversample_factor = 1;
        if (properties->three_one_fm) {
            oversample_factor = 4;
        }
        
        // Oscillator 1
        frequencies[OSC1] = osc1_freq/INTERNAL_SAMPLE_RATE/oversample_factor;
        frequencies_with_sync[OSC1] = frequencies[OSC1];
        
        // Oscillator 2
        frequencies[OSC2] = osc2_freq/INTERNAL_SAMPLE_RATE/oversample_factor;
        frequencies_with_sync[OSC2] = frequencies[OSC2];
        if (properties->one_two_sync && frequencies[OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
            frequencies_with_sync[OSC2] = frequencies[OSC1];
        }
        
        // Oscillator 3
        frequencies[OSC3] = osc3_freq/INTERNAL_SAMPLE_RATE/oversample_factor;
        frequencies_with_sync[OSC3] = frequencies[OSC3];
        
        if (oversample_factor == 1) {
            frequencies_offsets[OSC1] = 0.0;
            if (cross_fade_counter < OSC_UPDATE_DIVIDER) {
                output = zeros;
                wavetables->waveforms_tick_no_incr(voice, &output, &x);
                TJBox_Float32 cross_fader = (TJBox_Float32)cross_fade_counter/OSC_UPDATE_DIVIDER;
                float4x32 cross_fader_vec = {cross_fader, cross_fader, cross_fader, cross_fader};
                output_prev = zeros;
                wavetables->waveforms_prev_tick(voice, &output_prev, &x, frequencies_with_sync, frequencies_offsets, &frequencies_filtered);
                output = cross_fader_vec*output + (ones - cross_fader_vec)*output_prev;
            }
            else {
                output = zeros;
                wavetables->waveforms_tick(voice, &output, &x, frequencies_with_sync, frequencies_offsets, &frequencies_filtered);
            }
        }
        else {
            // three_one_fm
            for (int i = 0; i < oversample_factor; i++) {
                frequencies_offsets[OSC1] = oversample_factor*frequencies_filtered[OSC1]*output[OSC3];
                if (cross_fade_counter < OSC_UPDATE_DIVIDER) {
                    output = zeros;
                    wavetables->waveforms_tick_no_incr(voice, &output, &x);
                    TJBox_Float32 cross_fader = (TJBox_Float32)cross_fade_counter/OSC_UPDATE_DIVIDER;
                    float4x32 cross_fader_vec = {cross_fader, cross_fader, cross_fader, cross_fader};
                    output_prev = zeros;
                    wavetables->waveforms_prev_tick(voice, &output_prev, &x, frequencies_with_sync, frequencies_offsets, &frequencies_filtered);
                    output = cross_fader_vec*output + (ones - cross_fader_vec)*output_prev;
                }
                else {
                    output = zeros;
                    wavetables->waveforms_tick(voice, &output, &x, frequencies_with_sync, frequencies_offsets, &frequencies_filtered);
                }
                calc_samples->pushSample(output);
            }
            oversampler->downsample(calc_samples, out_samples, oversample_factor);
            output = out_samples->popSample();
        }
        if (cross_fade_counter < OSC_UPDATE_DIVIDER) {
            cross_fade_counter++;
        }
        
        float4x32 unison_normalizer_vec = ones;       
        //output *= eights*unison_normalizer_vec;
        output *= fours*unison_normalizer_vec;
        
		if (outputs) {
		}
        
        force_update = false;
        
        return output;
    }
};
