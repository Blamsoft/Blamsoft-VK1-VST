#define NUM_STAGES 3
#define ID_ENV1 0
#define ID_ENV2 1

#define ENV_PROPERTIES_DIVIDER 4

class envelope_t {
private:
	// data
    int phase;
    my_rand_t *my_rand;
	int id;
	int waveform_counter;
	int properties_counter;
	TJBox_Float32 output;
	TJBox_Float32 output_filtered;
	TJBox_Float32 iir_new_amount;
	TJBox_Float32 waveform;
	TJBox_Float32 time_values[3];
	TJBox_Float32 now;
    int cur_stage_number;
	TJBox_Float32 cur_stage_fraction;
	TJBox_Float32 curve_prev;
	TJBox_Float32 exp_c_prev;
	TJBox_Float32 exp_neg_c_prev;
	TJBox_Float32 start_time_prev;
	TJBox_Float32 exp_opt;
	TJBox_Float32 my_init_level;
	TJBox_Float32 next_init_level;
	TJBox_Float32 now_prev;
	TJBox_Float32 my_sustain_level;
	// properties
    TJBox_Float32 properties_level_0;
    TJBox_Float32 properties_level_1;
    TJBox_Float32 properties_level_2;
    TJBox_Float32 properties_level_3;
    TJBox_Float32 properties_time_1_value;
    TJBox_Float32 properties_time_2_value;
    TJBox_Float32 properties_time_3_value;
    int properties_time_1_synced;
    int properties_time_2_synced;
    int properties_time_3_synced;
    TJBox_Float32 properties_curve_1_value;
    TJBox_Float32 properties_curve_2_value;
    TJBox_Float32 properties_curve_3_value;
    int properties_sustain_stage_value;
    int properties_end_stage_value;
    int properties_time_mode;
    int properties_loop_mode;
    int properties_loop_sync;
    int properties_loop_start;
    int properties_loop_end;
	// functions
	void refresh_properties(void);
	TJBox_Float32 get_time_synced(int time_synced);
	TJBox_Float32 get_loop_time(int setting);
	TJBox_Float32 start_time_lookup(void);
	TJBox_Float32 start_time_lookup(int stage);
	TJBox_Float32 end_time_lookup(void);
	TJBox_Float32 end_time_lookup(int stage);
	int stage_lookup(void);
	TJBox_Float32 start_level_lookup(int stage);
	TJBox_Float32 finish_level_lookup(int stage);
	TJBox_Float32 waveform_lookup(TJBox_Float32 sustain_level=-1, TJBox_Float32 init_level=-1);
	void get_time_values(void);
	void unpack_curves(const char *curves);
	void unpack_times_synced(const char *times_synced);
	void unpack_settings(const char *settings);
	// GUI Interface
	class data_t const *const properties;
public:
	// data
	// Public Interface
    void copy(envelope_t *prev);
	void update(bool held);
    void reset();
    void reset_random(void);
	envelope_t(data_t const *const properties_init, int id);
    ~envelope_t();
	TJBox_Float32 tick(bool held, int ext_divider, int waveform_divider);
};
