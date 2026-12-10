class circular_buffer_simd_t {
private:
	float4x32 *samples;
	int buffer_size;
	int head;
	int tail;
public:
	circular_buffer_simd_t();
    ~circular_buffer_simd_t();
	void pushSample(float4x32 sample);
	float4x32 popSample();
	float4x32 readSample(int i);
	void moveTail(int i);
	bool isEmpty();
	int offset();
	void clear();
	void sync();
	float4x32 delayed(TJBox_Float32 d);
};
