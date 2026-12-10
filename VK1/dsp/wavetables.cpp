#include <cmath>
#include <stdlib.h>
#include <string.h>
#include <Accelerate/Accelerate.h>
#include "JukeboxTypes.h"
#include "simd.h"
#include "outputs.h"
#include "properties.h"
#include "dsp.h"
#include "oscillator_table.h"
#include "wavetables.h"

TJBox_Float32 wavetables_t::raw_waveform_interp(int osc, int pos, TJBox_Float32 index) {
    while (index < 0) {
        index += MIN_TABLE_SIZE<<OSC_CPU;
    }
    while (index >= MIN_TABLE_SIZE<<OSC_CPU) {
        index -= MIN_TABLE_SIZE<<OSC_CPU;
    }
    int i = (int)index;
    TJBox_Float32 frac = index - i;
    if (i == (MIN_TABLE_SIZE<<OSC_CPU)-1) {
        return (1.0f - frac)*(new_rand() + raw_waveforms[osc][(MIN_TABLE_SIZE<<OSC_CPU)*pos+(MIN_TABLE_SIZE<<OSC_CPU)-1]) + frac*(new_rand() + raw_waveforms[osc][(MIN_TABLE_SIZE<<OSC_CPU)*pos+0]);
    }
    else {
        return (1.0f - frac)*(new_rand() + raw_waveforms[osc][(MIN_TABLE_SIZE<<OSC_CPU)*pos+i]) + frac*(new_rand() + raw_waveforms[osc][(MIN_TABLE_SIZE<<OSC_CPU)*pos+i+1]);
    }
}

TJBox_Float32 wavetables_t::processed_waveform_interp(int voice, int osc, TJBox_Float32 index) {
    while (index < 0) {
        index += MIN_TABLE_SIZE<<OSC_CPU;
    }
    while (index >= MIN_TABLE_SIZE<<OSC_CPU) {
        index -= MIN_TABLE_SIZE<<OSC_CPU;
    }
    int i = (int)index;
    TJBox_Float32 frac = index - i;
	TJBox_Float32 output;
    if (i == (MIN_TABLE_SIZE<<OSC_CPU)-1) {
        output = (1.0f - frac)*current_processed_waveform[voice][osc][(MIN_TABLE_SIZE<<OSC_CPU)-1] + frac*current_processed_waveform[voice][osc][0];
    }
    else {
        output = (1.0f - frac)*current_processed_waveform[voice][osc][i] + frac*current_processed_waveform[voice][osc][i+1];
    }
	//WriteDebug("index: %f, output: %f, %f, %f\n", index, output, current_processed_waveform[osc][i], current_processed_waveform[osc][i+1]);
	return output;
}

