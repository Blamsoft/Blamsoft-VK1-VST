#include <string.h>
#include "JukeboxTypes.h"
#include "simd.h"
#include "circular_simd.h"

circular_buffer_simd_t::circular_buffer_simd_t() :
	head(0),
	tail(0) {
	buffer_size = 32768;
	samples = new float4x32[32768];
	for (int i = 0; i < buffer_size; i++) {
		samples[i] = zeros;
	}
}

circular_buffer_simd_t::~circular_buffer_simd_t() {
    delete[] samples;
}
