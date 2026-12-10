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
    class data_t const* const properties;
    class outputs_t* const outputs;
    // data
    //FFTSetup fft_setup;
    kiss_fftr_cfg fft_cfg_0;
    kiss_fftr_cfg ifft_cfg_0;
    kiss_fftr_cfg fft_cfg_1;
    kiss_fftr_cfg ifft_cfg_1;
    kiss_fftr_cfg fft_cfg_2;
    kiss_fftr_cfg ifft_cfg_2;
    TJBox_Float32* processed_waveform_pointers[NUM_VOICES][NUM_OSCILLATORS];
    TJBox_Float32* processed_waveform_pointers_prev[NUM_VOICES][NUM_OSCILLATORS];
    TJBox_Float32* processed_waveform_cross_fade_buffers[NUM_VOICES][NUM_OSCILLATORS];
    TJBox_Float32* processed_waveforms[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    kiss_fft_cpx* processed_waveforms_complex[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int use_counters[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_wavetable_select[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_wavetable_size[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_num_harm[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_position[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod1_select[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod1_amt[NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    TJBox_Float32* current_processed_waveform[NUM_VOICES][NUM_OSCILLATORS];
    kiss_fft_cpx* current_processed_waveform_complex[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_position[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_mod1_amt[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_wavetable_select[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_wavetable_size[NUM_VOICES][NUM_OSCILLATORS];
    int current_processed_waveform_mod1_select[NUM_VOICES][NUM_OSCILLATORS];
    int next_cache_loc[NUM_OSCILLATORS];
    int last_cache_loc[NUM_VOICES][NUM_OSCILLATORS];
    float4x32 iir_new_vec;
    float4x32 iir_old_vec;
    int seed = 0;
    // functions
    TJBox_Float32 raw_waveform_interp(int osc, int pos, TJBox_Float32 index);
    TJBox_Float32 processed_waveform_interp(int voice, int osc, TJBox_Float32 index);
    TJBox_Float32* raw_waveforms[NUM_OSCILLATORS];
    void display_raw_waveform(int osc, int pos);
    void display_current_processed_waveform(int voice, int osc);
    int wavetable_select[NUM_OSCILLATORS];
    bool reload[NUM_VOICES][NUM_OSCILLATORS];
    TJBox_Float32* lookup_processed_waveform(bool* miss, TJBox_Float32* cross_fade_buffer, int voice, int osc, int num_harm, int position, int mod1_select, int mod1_amt);
    void update_current_processed_waveform(int voice, int osc, int position, int mod1, int mod1_amt);
    void mod(int voice, int osc, int mod, int mod_amt);
    void mod_pd(TJBox_Float32* waveform, TJBox_Float32 amount);
    void mod_hard_sync(TJBox_Float32* waveform, TJBox_Float32 amount);
    void mod_soft_sync(TJBox_Float32* waveform, TJBox_Float32 amount);
    void seed_rand();
    float new_rand();
public:
    wavetables_t(data_t const* const properties_init, outputs_t* const outputs_init);
    ~wavetables_t();
    bool load_waveforms(int voice, float4x32 frequencies, int positions[NUM_OSCILLATORS], int mod1_selects[NUM_OSCILLATORS], int mod1_amts[NUM_OSCILLATORS]);
    void waveforms_tick_no_incr(int voice, float4x32* output, float4x32* x);
    void waveforms_prev_tick(int voice, float4x32* output, float4x32* x, float4x32 frequencies, float4x32 frequencies_offsets, float4x32* frequencies_filtered);
    void waveforms_tick(int voice, float4x32* output, float4x32* x, float4x32 frequencies, float4x32 frequencies_offsets, float4x32* frequencies_filtered);
    void decrement_use_counters(void);
};
