// circular_buffer_t

class circular_buffer_t {
private:
    double *samples;
    int buffer_size;
    int head;
    int tail;
public:
    circular_buffer_t();
    ~circular_buffer_t();
    void pushSample(double sample);
    double popSample();
    double readSample(int i);
    void moveTail(int i);
    bool isEmpty();
    int offset();
    void clear();
    void sync();
    double delayed(TJBox_Float32 d);
};
