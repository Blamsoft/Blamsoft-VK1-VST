#define SAMPLES_PER_ZERO_CROSSING 512
#define RESAMPLE_KAISER_BETA 8
#define NUMBER_OF_ZERO_CROSSINGS 6

class circular_buffer_simd_t;

class resample_simd_t {
public:
    resample_simd_t(void);
    ~resample_simd_t();
    int ccrma(circular_buffer_simd_t *input,
              circular_buffer_simd_t *output,
              double rho,
              bool move_index);
private:
    void create_window(int number_of_zero_crossings);
    // windowed sinc
    TJBox_Float32 *h;
    double index_up;
    double index_dn;
};
