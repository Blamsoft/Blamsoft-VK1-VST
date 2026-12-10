#define USE_COUNTERS_DIVIDER 1024
#define NUM_VOICES 1
#define NUM_OSCILLATORS 3
#define OSC_CPU 2

#define MOD_SELECT_OFF 0
#define MOD_SELECT_PD 1
#define MOD_SELECT_HARD_SYNC 2
#define MOD_SELECT_SOFT_SYNC 3
#define NUM_CACHED_WAVETABLES 1024
#define NUM_GUI_HARMONICS 26
#define IN_USE 2
#define MIN_TABLE_SIZE 512
#define MAX_TABLE_SIZE 2048
#define MOD_AMT_MAX 2047

class wavetables_t {
private:
    // GUI Interface
    class data_t const *const properties;
    class outputs_t *const outputs;
    // data
    FFTSetup fft_setup;
    TJBox_Float32 *processed_waveform_pointers[NUM_VOICES][NUM_OSCILLATORS];
    TJBox_Float32 *processed_waveform_pointers_prev[NUM_VOICES][NUM_OSCILLATORS];
    TJBox_Float32 *processed_waveform_cross_fade_buffers[NUM_VOICES][NUM_OSCILLATORS];
    TJBox_Float32 *processed_waveforms[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    DSPSplitComplex processed_waveforms_complex[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int use_counters[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
	int processed_waveforms_wavetable_select[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_wavetable_size[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_num_harm[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_position[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod1_select[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod1_amt[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    TJBox_Float32 *current_processed_waveform[NUM_VOICES][NUM_OSCILLATORS];
    DSPSplitComplex current_processed_waveform_complex[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_position[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_mod1_amt[NUM_VOICES][NUM_OSCILLATORS];
	int current_processed_waveform_wavetable_select[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_wavetable_size[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_mod1_select[NUM_VOICES][NUM_OSCILLATORS];
    int next_cache_loc[NUM_OSCILLATORS];
    int last_cache_loc[NUM_VOICES][NUM_OSCILLATORS];
    float4x32 iir_new_vec;
    float4x32 iir_old_vec;
    // functions
    TJBox_Float32 raw_waveform_interp(int osc,  int pos, TJBox_Float32 index);
    TJBox_Float32 processed_waveform_interp(int voice, int osc, TJBox_Float32 index);
public:
    TJBox_Float32 *raw_waveforms[NUM_OSCILLATORS];
    void display_raw_waveform(int osc, int pos);
    void display_current_processed_waveform(int voice, int osc);
    int wavetable_select[NUM_OSCILLATORS];
	bool reload[NUM_VOICES][NUM_OSCILLATORS];
    
    wavetables_t(data_t const *const properties_init, outputs_t *const outputs_init) : properties(properties_init), outputs(outputs_init) {
        fft_setup = vDSP_create_fftsetup(9+OSC_CPU, kFFTRadix2);
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            next_cache_loc[osc] = 0;
            raw_waveforms[osc] = (float*)oscillator_table;
            for (int voice = 0; voice < NUM_VOICES; voice++) {
                current_processed_waveform[voice][osc] = new TJBox_Float32[MAX_TABLE_SIZE];
                memset(current_processed_waveform[voice][osc], 0, MAX_TABLE_SIZE*sizeof(TJBox_Float32));
                current_processed_waveform_complex[voice][osc].realp = new TJBox_Float32[MAX_TABLE_SIZE/2];
                current_processed_waveform_complex[voice][osc].imagp = new TJBox_Float32[MAX_TABLE_SIZE/2];
                current_processed_waveform_position[voice][osc] = -1;
                current_processed_waveform_mod1_amt[voice][osc] = -1;
                current_processed_waveform_wavetable_select[voice][osc] = -1;
                current_processed_waveform_wavetable_size[voice][osc] = -1;
                current_processed_waveform_mod1_select[voice][osc] = -1;
                reload[voice][osc] = false;
            }
            for (int j = 0; j < NUM_CACHED_WAVETABLES; j++) {
                use_counters[osc][j] = 0;
                processed_waveforms[osc][j] = new TJBox_Float32[MAX_TABLE_SIZE+1];
                memset(processed_waveforms[osc][j], 0, (MAX_TABLE_SIZE+1)*sizeof(TJBox_Float32));
                processed_waveforms_complex[osc][j].realp = new TJBox_Float32[MAX_TABLE_SIZE/2];
                processed_waveforms_complex[osc][j].imagp = new TJBox_Float32[MAX_TABLE_SIZE/2];
                processed_waveforms_wavetable_select[osc][j] = -1;
                processed_waveforms_wavetable_size[osc][j] = -1;
                processed_waveforms_num_harm[osc][j] = -1;
                processed_waveforms_mod1_select[osc][j] = -1;
                processed_waveforms_position[osc][j] = -1;
                processed_waveforms_mod1_amt[osc][j] = -1;
            }
            for (int voice = 0; voice < NUM_VOICES; voice++) {
                processed_waveform_cross_fade_buffers[voice][osc] = new TJBox_Float32[MAX_TABLE_SIZE+1];
                memset(processed_waveform_cross_fade_buffers[voice][osc], 0, (MAX_TABLE_SIZE+1)*sizeof(TJBox_Float32));
                processed_waveform_pointers[voice][osc] = processed_waveform_cross_fade_buffers[voice][osc];
                processed_waveform_pointers_prev[voice][osc] = processed_waveform_cross_fade_buffers[voice][osc];
                last_cache_loc[voice][osc] = 0;
            }
            wavetable_select[osc] = -1;
        }
        TJBox_Float32 iir_new = 0.2f;
        float4x32 iir_new_vec_tmp = {iir_new, iir_new, iir_new, iir_new};
        iir_new_vec = iir_new_vec_tmp;
        iir_old_vec = ones - iir_new_vec;
    }
    
    ~wavetables_t() {
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            for (int voice = 0; voice < NUM_VOICES; voice++) {
                delete[] current_processed_waveform[voice][osc];
                delete[] current_processed_waveform_complex[voice][osc].realp;
                delete[] current_processed_waveform_complex[voice][osc].imagp;
            }
            for (int j = 0; j < NUM_CACHED_WAVETABLES; j++) {
                delete[] processed_waveforms[osc][j];
                delete[] processed_waveforms_complex[osc][j].realp;
                delete[] processed_waveforms_complex[osc][j].imagp;;
            }
            for (int voice = 0; voice < NUM_VOICES; voice++) {
                delete[] processed_waveform_cross_fade_buffers[voice][osc];
            }
        }
    }
    
    inline void decrement_use_counters(void) {
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            for (int j = 0; j < NUM_CACHED_WAVETABLES; j++) {
                if (use_counters[osc][j] > 0) {
                    use_counters[osc][j]--;
                }
            }
        }
    }
    
    inline TJBox_Float32 *lookup_processed_waveform(bool *miss, TJBox_Float32 *cross_fade_buffer, int voice, int osc, int num_harm, int position, int mod1_select, int mod1_amt) {
        // Look in cache
        int cache_loc_pos = last_cache_loc[voice][osc];
        int cache_loc_neg = last_cache_loc[voice][osc];
        for (int i = 0; i < NUM_CACHED_WAVETABLES/2; i++) {
            if (processed_waveforms_num_harm[osc][cache_loc_neg] == num_harm &&
                processed_waveforms_position[osc][cache_loc_neg] == position &&
                processed_waveforms_mod1_amt[osc][cache_loc_neg] == mod1_amt &&
				processed_waveforms_mod1_select[osc][cache_loc_neg] == mod1_select &&
				processed_waveforms_wavetable_select[osc][cache_loc_neg] == wavetable_select[osc] &&
                processed_waveforms_wavetable_size[osc][cache_loc_neg] == OSC_CPU) {
                use_counters[osc][cache_loc_neg] = IN_USE;
				last_cache_loc[voice][osc] = cache_loc_neg;
                return processed_waveforms[osc][cache_loc_neg];
            }
            cache_loc_neg--;
            if (cache_loc_neg < 0) {
                cache_loc_neg += NUM_CACHED_WAVETABLES;
            }
            cache_loc_pos++;
            if (cache_loc_pos > NUM_CACHED_WAVETABLES) {
                cache_loc_pos -= NUM_CACHED_WAVETABLES;
            }
            if (processed_waveforms_num_harm[osc][cache_loc_pos] == num_harm &&
                processed_waveforms_position[osc][cache_loc_pos] == position &&
                processed_waveforms_mod1_amt[osc][cache_loc_pos] == mod1_amt &&
                processed_waveforms_mod1_select[osc][cache_loc_pos] == mod1_select &&
                processed_waveforms_wavetable_select[osc][cache_loc_pos] == wavetable_select[osc] &&
                processed_waveforms_wavetable_size[osc][cache_loc_pos] == OSC_CPU) {
                use_counters[osc][cache_loc_pos] = IN_USE;
                last_cache_loc[voice][osc] = cache_loc_pos;
                return processed_waveforms[osc][cache_loc_pos];
            }
        }
        // Miss
        *miss = true;
        int cache_loc = last_cache_loc[voice][osc];
        for (int i = 0; i < (MIN_TABLE_SIZE<<OSC_CPU)+1; i++) {
            cross_fade_buffer[i] = processed_waveforms[osc][cache_loc][i];
        }
        // Kick one out
        cache_loc = next_cache_loc[osc];
        while (use_counters[osc][cache_loc] > 0) {
            cache_loc++;
            cache_loc %= NUM_CACHED_WAVETABLES;
            if (cache_loc == 0) {
                break;
            }
        }
		// Set up next time
		next_cache_loc[osc] = cache_loc + 1;
		next_cache_loc[osc] %= NUM_CACHED_WAVETABLES;
        // If current processed waveform has changed, need a new fft
        if (current_processed_waveform_position[voice][osc] != position ||
            current_processed_waveform_mod1_amt[voice][osc] != mod1_amt ||
			current_processed_waveform_mod1_select[voice][osc] != mod1_select ||
			current_processed_waveform_wavetable_select[voice][osc] != wavetable_select[osc] ||
            current_processed_waveform_wavetable_size[voice][osc] != OSC_CPU) {
            
            // Look for another voice's waveform
            int waveform_voice = -1;
            for (int v = 0; v < NUM_VOICES; v++) {
                if (v == voice) {
                    continue;
                }
                if (current_processed_waveform_position[v][osc] == position &&
                    current_processed_waveform_mod1_amt[v][osc] == mod1_amt &&
                    current_processed_waveform_mod1_select[v][osc] == mod1_select &&
                    current_processed_waveform_wavetable_select[v][osc] == wavetable_select[osc] &&
                    current_processed_waveform_wavetable_size[v][osc] == OSC_CPU) {
                    
                    waveform_voice = v;
                    break;
                }
            }
            if (waveform_voice < 0) {
				update_current_processed_waveform(voice, osc, position, mod1_select, mod1_amt);
                // JBox_FFTRealForward(9+OSC_CPU, current_processed_waveform[voice][osc]);
                vDSP_ctoz((DSPComplex*)current_processed_waveform[voice][osc], 2, &current_processed_waveform_complex[voice][osc], 1, (MIN_TABLE_SIZE<<OSC_CPU)/2);
                // Do real->complex forward FFT
                vDSP_fft_zrip(fft_setup, &current_processed_waveform_complex[voice][osc], 1, 9+OSC_CPU, kFFTDirection_Forward);
                // Remove DC
                current_processed_waveform_complex[voice][osc].realp[0] = 0.0;
                current_processed_waveform_complex[voice][osc].imagp[0] = 0.0;
            }
            else {
                // use existing waveform
                for (int i = 0; i < MIN_TABLE_SIZE<<OSC_CPU; i++) {
                    current_processed_waveform[voice][osc][i] = current_processed_waveform[waveform_voice][osc][i];
                }
            }
            
            //WriteDebug("Forward FFT! cache_loc = %d, osc = %d, wave = %d, num_harm = %d, position = %d, mod1_amt = %d, mod2_amt = %d\n", cache_loc, osc, wave, num_harm, position, mod1_amt, mod2_amt);
            current_processed_waveform_position[voice][osc] = position;
            current_processed_waveform_mod1_amt[voice][osc] = mod1_amt;
			current_processed_waveform_mod1_select[voice][osc] = mod1_select;
			current_processed_waveform_wavetable_select[voice][osc] = wavetable_select[osc];
            current_processed_waveform_wavetable_size[voice][osc] = OSC_CPU;
		}
        // Anti-aliasing
        int i = 0;
        for (i = 0; i < 1+1*num_harm; i++) {
            processed_waveforms_complex[osc][cache_loc].realp[i] = current_processed_waveform_complex[voice][osc].realp[i];
            processed_waveforms_complex[osc][cache_loc].imagp[i] = current_processed_waveform_complex[voice][osc].imagp[i];
        }
        for (; i < (MIN_TABLE_SIZE<<OSC_CPU)/2; i++) {
            processed_waveforms_complex[osc][cache_loc].realp[i] = 0.0;
            processed_waveforms_complex[osc][cache_loc].imagp[i] = 0.0;
        }
        // Convert to time domain
        // JBox_FFTRealInverse(9+OSC_CPU, processed_waveforms[osc][cache_loc]);
        vDSP_fft_zrip(fft_setup, &processed_waveforms_complex[osc][cache_loc], 1, 9+OSC_CPU, kFFTDirection_Inverse);
        // This leaves result in packed format. Here we unpack it into a real vector.
        vDSP_ztoc(&processed_waveforms_complex[osc][cache_loc], 1, (DSPComplex*)processed_waveforms[osc][cache_loc], 2, (MIN_TABLE_SIZE<<OSC_CPU)/2);
        // Neither the forward nor inverse FFT does any scaling. Here we compensate for that.
        float scale = 0.5f/(MIN_TABLE_SIZE<<OSC_CPU);
        vDSP_vsmul(processed_waveforms[osc][cache_loc], 1, &scale, processed_waveforms[osc][cache_loc], 1, MIN_TABLE_SIZE<<OSC_CPU);
        processed_waveforms[osc][cache_loc][MIN_TABLE_SIZE<<OSC_CPU] = processed_waveforms[osc][cache_loc][0];
        // Store settings for new waveform
        processed_waveforms_num_harm[osc][cache_loc] = num_harm;
        processed_waveforms_position[osc][cache_loc] = position;
        processed_waveforms_mod1_amt[osc][cache_loc] = mod1_amt;
		processed_waveforms_mod1_select[osc][cache_loc] = mod1_select;
		processed_waveforms_wavetable_select[osc][cache_loc] = wavetable_select[osc];
        processed_waveforms_wavetable_size[osc][cache_loc] = OSC_CPU;
        // This waveform is the latest
        use_counters[osc][cache_loc] = IN_USE;
        last_cache_loc[voice][osc] = cache_loc;
        //WriteDebug("Cache miss! cache_loc = %d, osc = %d, wave = %d, num_harm = %d, position = %d, mod1_amt = %d, mod2_amt = %d\n", cache_loc, osc, wave, num_harm, position, mod1_amt, mod2_amt);
        return processed_waveforms[osc][cache_loc];
    }
    
    #include <chrono>
    int seed = 0;
    inline void seed_rand() {
        std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();
        std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
        auto time_span = t2 - t1;
        
        int new_seed = 1000000000*time_span.count();
        if (new_seed != seed) {
            seed = new_seed;
            srand(seed);
        }
    }
    
    inline float new_rand() {
        float my_rand = 1.e-3f*rand()/RAND_MAX;
        return my_rand;
    }
       
    inline bool load_waveforms(int voice, float4x32 frequencies, int positions[NUM_OSCILLATORS],
                               int mod1_selects[NUM_OSCILLATORS], int mod1_amts[NUM_OSCILLATORS]) {
        bool cross_fade = false;
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            int max_num_harm = 0;
            int num_harm;
            num_harm = 1 + (int)((0.5f - frequencies[osc])/frequencies[osc]);
            if (frequencies[osc] > 0.5f) {
                num_harm = 0;
            }
            else if (num_harm > (MIN_TABLE_SIZE<<OSC_CPU)/2-1) {
                num_harm = (MIN_TABLE_SIZE<<OSC_CPU)/2-1;
            }
            if (num_harm > max_num_harm) {
                max_num_harm = num_harm;
            }
            //WriteDebug("osc: %d uni: %d, num harm: %d, max num harm: %d, frequency: %f\n", osc, uni, num_harm, max_num_harm, frequencies[osc]);
            bool miss = false;
            TJBox_Float32 *cross_fade_buffer = processed_waveform_cross_fade_buffers[voice][osc];
            TJBox_Float32 *processed_waveform_buffer;
            // use max_num_harm always for CPU savings
            processed_waveform_buffer = lookup_processed_waveform(&miss, cross_fade_buffer, voice, osc, max_num_harm, positions[osc],
                                                                  mod1_selects[osc], mod1_amts[osc]);
            if (miss) {
                // need to use buffer in case current waveform is replaced
                processed_waveform_pointers_prev[voice][osc] = cross_fade_buffer;
                cross_fade = true;
            }
            else if (processed_waveform_buffer != processed_waveform_pointers[voice][osc]) {
                // cache hit but different waveform
                processed_waveform_pointers_prev[voice][osc] = processed_waveform_pointers[voice][osc];
                cross_fade = true;
            }
            else {
                // same waveform
                processed_waveform_pointers_prev[voice][osc] = processed_waveform_pointers[voice][osc];
            }
            processed_waveform_pointers[voice][osc] = processed_waveform_buffer;
        }
        return cross_fade;
    }
    
    inline void waveforms_tick_no_incr(int voice, float4x32 *output, float4x32 *x) {
        TJBox_Float32 table_size = (TJBox_Float32)(MIN_TABLE_SIZE<<OSC_CPU);
        const float4x32 table_size_vec = {table_size, table_size, table_size, table_size};
        const float4x32 ones_float = {1.0f, 1.0f, 1.0f, 1.0f};
        const int4x32 ones_int = {1, 1, 1, 1};
        float4x32 index = *x*table_size_vec;
        int4x32 index_int = __builtin_convertvector(index, int4x32);
        int4x32 index_int_plus_one = index_int + ones_int;
        float4x32 frac = index - __builtin_convertvector(index_int, float4x32);
        float4x32 sample_0;
        float4x32 sample_1;
        float4x32 sample;
        sample_0 = zeros;
        sample_1 = zeros;
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            sample_0[osc] = processed_waveform_pointers[voice][osc][index_int[osc]];
            sample_1[osc] = processed_waveform_pointers[voice][osc][index_int_plus_one[osc]];
        }
        sample = (ones_float - frac)*sample_0 + frac*sample_1;
        *output += sample;
    }
    
    inline void waveforms_tick(int voice, float4x32 *output, float4x32 *x, float4x32 frequencies, float4x32 frequencies_offsets, float4x32 *frequencies_filtered) {
        TJBox_Float32 table_size = (TJBox_Float32)(MIN_TABLE_SIZE<<OSC_CPU);
        const float4x32 table_size_vec = {table_size, table_size, table_size, table_size};
        const float4x32 ones_float = {1.0f, 1.0f, 1.0f, 1.0f};
        const int4x32 ones_int = {1, 1, 1, 1};
        float4x32 index = *x*table_size_vec;
        int4x32 index_int = __builtin_convertvector(index, int4x32);
        int4x32 index_int_plus_one = index_int + ones_int;
        float4x32 frac = index - __builtin_convertvector(index_int, float4x32);
        float4x32 sample_0;
        float4x32 sample_1;
        float4x32 sample;
        sample_0 = zeros;
        sample_1 = zeros;
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            sample_0[osc] = processed_waveform_pointers[voice][osc][index_int[osc]];
            sample_1[osc] = processed_waveform_pointers[voice][osc][index_int_plus_one[osc]];
        }
        sample = (ones_float - frac)*sample_0 + frac*sample_1;
        *output += sample;
        *frequencies_filtered = iir_old_vec*(*frequencies_filtered) + iir_new_vec*frequencies;
        *x += *frequencies_filtered + frequencies_offsets;
        *x += sixteens;
        int4x32 x_int = __builtin_convertvector(*x, int4x32);
        *x -= __builtin_convertvector(x_int, float4x32);
    }
    
    inline void waveforms_prev_tick(int voice, float4x32 *output, float4x32 *x, float4x32 frequencies, float4x32 frequencies_offsets, float4x32 *frequencies_filtered) {
        TJBox_Float32 table_size = (TJBox_Float32)(MIN_TABLE_SIZE<<OSC_CPU);
        const float4x32 table_size_vec = {table_size, table_size, table_size, table_size};
        const float4x32 ones_float = {1.0f, 1.0f, 1.0f, 1.0f};
        const int4x32 ones_int = {1, 1, 1, 1};
        float4x32 index = *x*table_size_vec;
        int4x32 index_int = __builtin_convertvector(index, int4x32);
        int4x32 index_int_plus_one = index_int + ones_int;
        float4x32 frac = index - __builtin_convertvector(index_int, float4x32);
        float4x32 sample_0;
        float4x32 sample_1;
        float4x32 sample;
        sample_0 = zeros;
        sample_1 = zeros;
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            sample_0[osc] = processed_waveform_pointers_prev[voice][osc][index_int[osc]];
            sample_1[osc] = processed_waveform_pointers_prev[voice][osc][index_int_plus_one[osc]];
        }
        sample = (ones_float - frac)*sample_0 + frac*sample_1;
        *output += sample;
        *frequencies_filtered = iir_old_vec*(*frequencies_filtered) + iir_new_vec*frequencies;
        *x += *frequencies_filtered + frequencies_offsets;
        *x += sixteens;
        int4x32 x_int = __builtin_convertvector(*x, int4x32);
        *x -= __builtin_convertvector(x_int, float4x32);
    }
    
	inline void update_current_processed_waveform(int voice, int osc, int position, int mod1, int mod1_amt) {
		if (raw_waveforms[osc]) {
            int h = 0;
            seed_rand();
            for (int i = 0; i < MAX_TABLE_SIZE; i += 4>>OSC_CPU) {
                current_processed_waveform[voice][osc][h] = new_rand() + raw_waveforms[osc][MAX_TABLE_SIZE*position+i];
                h++;
            }
		}
        mod(voice, osc, mod1, mod1_amt);
        //WriteDebug("Current processed waveform! osc = %d, wave = %d, position = %d, mod1_amt = %d, mod2_amt = %d\n", osc, wave, position, mod1_amt, mod2_amt);
    }
    
    inline void mod(int voice, int osc, int mod, int mod_amt) {
        if (mod == MOD_SELECT_OFF) {
        }
        else if (mod == MOD_SELECT_PD) {
            mod_pd(current_processed_waveform[voice][osc], (TJBox_Float32)mod_amt/MOD_AMT_MAX);
        }
        else if (mod == MOD_SELECT_HARD_SYNC) {
            mod_hard_sync(current_processed_waveform[voice][osc], (TJBox_Float32)mod_amt/MOD_AMT_MAX);
        }
        else if (mod == MOD_SELECT_SOFT_SYNC) {
            mod_soft_sync(current_processed_waveform[voice][osc], (TJBox_Float32)mod_amt/MOD_AMT_MAX);
        }
    }
    
    inline void mod_pd(TJBox_Float32 *waveform, TJBox_Float32 amount) {
        amount = 0.1f + 0.8f*amount;
        TJBox_Float32 output[MAX_TABLE_SIZE];
        TJBox_Float32 location = 0.0;
        for (int i = 0; i < MIN_TABLE_SIZE<<OSC_CPU; i++) {
            int loc_int_0 = (int)location;
            TJBox_Float32 frac = location - loc_int_0;
            int loc_int_1 = loc_int_0 + 1;
            if (loc_int_0 >= MIN_TABLE_SIZE<<OSC_CPU) {
                loc_int_0 -= MIN_TABLE_SIZE<<OSC_CPU;
            }
            if (loc_int_1 >= MIN_TABLE_SIZE<<OSC_CPU) {
                loc_int_1 -= MIN_TABLE_SIZE<<OSC_CPU;
            }
            output[i] = (1 - frac)*waveform[loc_int_0] +  frac*waveform[loc_int_1];
            TJBox_Float32 offset = 0.0;
            if (i < amount*(MIN_TABLE_SIZE<<OSC_CPU)) {
                offset = 0.5f/amount;
            }
            else {
                offset = 0.5f/(1.0f-amount);
            }
            location += offset;
        }
        for (int i = 0; i < MIN_TABLE_SIZE<<OSC_CPU; i++) {
            waveform[i] = output[i];
        }
    }
    
    inline void mod_hard_sync(TJBox_Float32 *waveform, TJBox_Float32 amount) {
        amount *= 8;
        TJBox_Float32 output[MAX_TABLE_SIZE];
        TJBox_Float32 location = 0.0;
        for (int i = 0; i < MIN_TABLE_SIZE<<OSC_CPU; i++) {
            int loc_int_0 = (int)location;
            TJBox_Float32 frac = location - loc_int_0;
            int loc_int_1 = loc_int_0 + 1;
            //loc_int_0 %= MIN_TABLE_SIZE<<OSC_CPU;
            //loc_int_1 %= MIN_TABLE_SIZE<<OSC_CPU;
            while (loc_int_0 >= MIN_TABLE_SIZE<<OSC_CPU) {
                loc_int_0 -= MIN_TABLE_SIZE<<OSC_CPU;
            }
            while (loc_int_1 >= MIN_TABLE_SIZE<<OSC_CPU) {
                loc_int_1 -= MIN_TABLE_SIZE<<OSC_CPU;
            }
            output[i] = (1 - frac)*waveform[loc_int_0] +  frac*waveform[loc_int_1];
            location += amount;
        }
        for (int i = 0; i < MIN_TABLE_SIZE<<OSC_CPU; i++) {
            waveform[i] = output[i];
        }
    }
    
    inline void mod_soft_sync(TJBox_Float32 *waveform, TJBox_Float32 amount) {
        amount *= 8;
        TJBox_Float32 output[MAX_TABLE_SIZE];
        TJBox_Float32 location = 0.5f*(MIN_TABLE_SIZE<<OSC_CPU) - 0.5f*amount*(MIN_TABLE_SIZE<<OSC_CPU);
        for (int i = 0; i < MIN_TABLE_SIZE<<OSC_CPU; i++) {
            int loc_int_0 = (int)location;
            if (location < 0) {
                loc_int_0 -= 1;
            }
            TJBox_Float32 frac = location - loc_int_0;
            int loc_int_1;
            if (loc_int_0 >= (MIN_TABLE_SIZE<<OSC_CPU)) {
                loc_int_0 = (MIN_TABLE_SIZE<<OSC_CPU) - 1 - loc_int_0;
                loc_int_1 = loc_int_0 - 1;
            }
            else {
                loc_int_1 = loc_int_0 + 1;
            }
            //loc_int_0 %= MIN_TABLE_SIZE<<OSC_CPU;
            //loc_int_1 %= MIN_TABLE_SIZE<<OSC_CPU;
            while (loc_int_0 >= MIN_TABLE_SIZE<<OSC_CPU) {
                loc_int_0 -= MIN_TABLE_SIZE<<OSC_CPU;
            }
            while (loc_int_1 >= MIN_TABLE_SIZE<<OSC_CPU) {
                loc_int_1 -= MIN_TABLE_SIZE<<OSC_CPU;
            }
            while (loc_int_0 < 0) {
                loc_int_0 += MIN_TABLE_SIZE<<OSC_CPU;
            }
            while (loc_int_1 < 0) {
                loc_int_1 += MIN_TABLE_SIZE<<OSC_CPU;
            }
            output[i] = (1 - frac)*waveform[loc_int_0] +  frac*waveform[loc_int_1];
            location += amount;
        }
        for (int i = 0; i < MIN_TABLE_SIZE<<OSC_CPU; i++) {
            waveform[i] = output[i];
        }
    }
};
