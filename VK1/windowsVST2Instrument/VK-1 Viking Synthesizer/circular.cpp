#include <string.h>
#include "JukeboxTypes.h"
#include "circular.h"

circular_buffer_t::circular_buffer_t() :
	head(0),
	tail(0) {
	buffer_size = 32768;
	samples = new double[32768];
	for (int i = 0; i < buffer_size; i++) {
		samples[i] = 0.0;
	}
}

circular_buffer_t::~circular_buffer_t() {
    delete[] samples;
}

// circular_buffer_t
void circular_buffer_t::pushSample(double sample) {
    samples[head++] = sample;
    if (head >= buffer_size) {
        head %= buffer_size;
    }
}

double circular_buffer_t::popSample(void) {
    double sample = samples[tail++];
    if (tail >= buffer_size) {
        tail %= buffer_size;
    }
    return sample;
}

double circular_buffer_t::readSample(int i) {
    i += tail;
    while (i < 0) {
        i += buffer_size;
    }
    if (i >= buffer_size) {
        i %= buffer_size;
    }
    return samples[i];
}

void circular_buffer_t::moveTail(int i) {
    tail += i;
    if (tail >= buffer_size) {
        tail %= buffer_size;
    }
}

bool circular_buffer_t::isEmpty(void) {
    return tail == head;
}

int circular_buffer_t::offset(void) {
    if (head < tail) {
        return head + buffer_size - tail;
    }
    else {
        return head - tail;
    }
}

void circular_buffer_t::clear(void) {
    for (int i = 0; i < buffer_size; i++) {
        samples[i] = 0.0;
    }
    head = tail = 0;
}

void circular_buffer_t::sync(void) {
    tail = head;
}

double circular_buffer_t::delayed(TJBox_Float32 d) {
    // order 1
    d++;
    int i0 = (int)d;
    int i1 = i0 + 1;
    TJBox_Float32 frac = d - i0;
    return (1.0 - frac) * readSample(-i0) + frac * readSample(-i1);

    /*
     // order 2
     int i1 = (int)(d+0.5);
     int i0 = i1 - 1;
     int i2 = i1 + 1;
     TJBox_Float32 eta = d - i1;
     TJBox_Float32 delta = 1 + eta;
     return (delta-1)*(delta-2)*0.5f*readSample(-i0) - delta*(delta-2)*readSample(-i1) + delta*(delta-1)*0.5f*readSample(-i2);
     */
}