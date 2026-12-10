#include <math.h>
#include <stdlib.h>
#include "JukeboxTypes.h"
#include "properties.h"
#include "simd.h"
#include "dsp.h"
#include "simd.h"
#include "envelope.h"

//#import <Foundation/Foundation.h>

envelope_t::envelope_t(data_t const *const properties_init, int id_init) : id(id_init), properties(properties_init) {
	waveform_counter = 0;
	properties_counter = 0;
	output = 0.0f;
	output_filtered = 0.0;
	iir_new_amount = 0.5f;
	waveform = 0.0;
	phase = 0;
	now = 0.0;
	cur_stage_number = 1;
	cur_stage_fraction = 0.0;
	my_init_level = 0.0;
	next_init_level = 0.0;
	curve_prev = -1.0;
	exp_c_prev = -1.0;
	exp_neg_c_prev = -1.0;
	start_time_prev = 0.0;
	exp_opt = 0.0;
	now_prev = 0.0;
	my_sustain_level = 0.0;
	for (int i = 0; i < NUM_STAGES; i++) {
		time_values[i] = 0.0;
	}
	properties_level_0 = 0.0;
	properties_level_1 = 1.0;
	properties_level_2 = 0.5;
	properties_level_3 = 0.0;
	properties_time_1_value = 1.0f;
	properties_time_2_value = 1.0f;
	properties_time_3_value = 1.0f;
	properties_curve_1_value = 0.5f;
	properties_curve_2_value = 0.5f;
	properties_curve_3_value = 0.5f;
    properties_time_1_synced = 0;
    properties_time_2_synced = 0;
    properties_time_3_synced = 0;
	properties_sustain_stage_value = 2;
	properties_end_stage_value = 3;
	properties_time_mode = 0;
	properties_loop_mode = 0;
	properties_loop_sync = 0;
    properties_loop_start = 0;
    properties_loop_end = 0;
    my_rand = new my_rand_t();
    my_rand->seed(id);
}

envelope_t::~envelope_t() {
    delete my_rand;
}

inline void envelope_t::refresh_properties(void) {
    switch (id) {
        case ID_ENV1: {
			properties_level_0 = 0.0f;
			properties_level_1 = 1.0f;
			properties_level_2 = 0.1f*properties->filter_sustain_value;
			properties_level_3 = 0.0;
            //TJBox_Float32 tau = 1.0f - expf(-1.0f);
            TJBox_Float32 tau = 0.7f;
            TJBox_Float32 env1_curve_value = 100.0f;
            const float attack_curve_divider = 200.0f;
            TJBox_Float32 curve = env1_curve_value/attack_curve_divider;
            TJBox_Float32 c = 0.2f*curve;
            TJBox_Float32 start_level = 0;
            TJBox_Float32 end_level = 1;
            TJBox_Float32 end_val = expf(-c);
            TJBox_Float32 time_compatibility = 2.0f;
            properties_time_1_value = (time_compatibility*(properties->filter_attack_value-0.001f)+0.001f) * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            const float decay_release_curve_divider = 1.5f;
            curve = env1_curve_value/decay_release_curve_divider;
            c = 0.2f*curve;
            start_level = 0;
            end_level = 1;
            end_val = expf(-c);
            properties_time_2_value = (time_compatibility*(properties->filter_decay_value-0.001f)+0.001f) * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            //curve = properties->env1_curve_value/2.0f;
            //c = curve/5.0f;
            //start_level = 0;
            //end_level = 1;
            //end_val = expf(-c);
            if (properties->release_on) {
                properties_time_3_value = (time_compatibility*(properties->filter_release_value-0.001f)+0.002f) * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            }
            else {
                properties_time_3_value = 0.005f * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            }
			properties_loop_mode = 0;
            properties_curve_1_value = env1_curve_value/attack_curve_divider;
            properties_curve_2_value = env1_curve_value/decay_release_curve_divider;
            properties_curve_3_value = env1_curve_value/decay_release_curve_divider;
            properties_time_1_synced = 0;
            properties_time_2_synced = 0;
            properties_time_3_synced = 0;
			properties_sustain_stage_value = 2;
            properties_end_stage_value = 3;
            properties_time_mode = 0;
            properties_loop_sync = 0;
            properties_loop_start = 0;
            properties_loop_end = 3;
            break;
        }
        case ID_ENV2: {
            properties_level_0 = 0.0f;
            properties_level_1 = 1.0f;
            properties_level_2 = 0.1f*properties->volume_sustain_value;
            properties_level_2 = properties_level_2*properties_level_2*properties_level_2;
            properties_level_3 = 0.0;
            //TJBox_Float32 tau = 1.0f - expf(-1.0f);
            TJBox_Float32 tau = 0.7f;
            TJBox_Float32 env2_curve_value = 100.0f;
            const float attack_curve_divider = 200.0f;
            TJBox_Float32 curve = env2_curve_value/attack_curve_divider;
            TJBox_Float32 c = 0.2f*curve;
            TJBox_Float32 start_level = 0;
            TJBox_Float32 end_level = 1;
            TJBox_Float32 end_val = expf(-c);
            TJBox_Float32 time_compatibility = 2.0f;
            properties_time_1_value = (time_compatibility*(properties->volume_attack_value-0.001f)+0.001f) * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            const float decay_release_curve_divider = 1.5f;
            curve = env2_curve_value/decay_release_curve_divider;
            c = curve/5.0f;
            start_level = 0;
            end_level = 1;
            end_val = expf(-c);
            properties_time_2_value = (time_compatibility*(properties->volume_decay_value-0.001f)+0.001f) * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            //curve = properties->env2_curve_value/2.0f;
            //c = curve/5.0f;
            //start_level = 0;
            //end_level = 1;
            //end_val = expf(-c);
            if (properties->release_on) {
                properties_time_3_value = (time_compatibility*(properties->volume_release_value-0.001f)+0.002f) * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            }
            else {
                properties_time_3_value = 0.005f * -tau*c/logf((tau - end_level)*(1.0f - end_val)/(start_level - end_level) + end_val);
            }
            properties_loop_mode = 0;
            properties_curve_1_value = env2_curve_value/attack_curve_divider;
            properties_curve_2_value = env2_curve_value/decay_release_curve_divider;
            properties_curve_3_value = env2_curve_value/decay_release_curve_divider;
            properties_time_1_synced = 0;
            properties_time_2_synced = 0;
            properties_time_3_synced = 0;
            properties_sustain_stage_value = 2;
            properties_end_stage_value = 3;
            properties_time_mode = 0;
            properties_loop_sync = 0;
            properties_loop_start = 0;
            properties_loop_end = 3;
            break;
        }
    }
}

/*
inline TJBox_Float32 envelope_t::get_time_synced(int time_synced) {
    TJBox_Float32 time = 0.0;
    TJBox_Float32 bar = 4*60/properties->tempo;
    switch (time_synced) {
        case ENV1_ATTACK_SYNCED_0:
            time = 0;
            break;
        case ENV1_ATTACK_SYNCED_1_128:
            time = bar/128;
            break;
        case ENV1_ATTACK_SYNCED_1_64:
            time = bar/64;
            break;
        case ENV1_ATTACK_SYNCED_1_32:
            time = bar/32;
            break;
        case ENV1_ATTACK_SYNCED_1_16T:
            time = bar/24;
            break;
        case ENV1_ATTACK_SYNCED_1_16:
            time = bar/16;
            break;
        case ENV1_ATTACK_SYNCED_1_8T:
            time = bar/12;
            break;
        case ENV1_ATTACK_SYNCED_3_32:
            time = 3*bar/32;
            break;
        case ENV1_ATTACK_SYNCED_1_8:
            time = bar/8;
            break;
        case ENV1_ATTACK_SYNCED_1_4T:
            time = bar/6;
            break;
        case ENV1_ATTACK_SYNCED_3_16:
            time = 3*bar/16;
            break;
        case ENV1_ATTACK_SYNCED_1_4:
            time = bar/4;
            break;
        case ENV1_ATTACK_SYNCED_3_8:
            time = 3*bar/8;
            break;
        case ENV1_ATTACK_SYNCED_1_2:
            time = bar/2;
            break;
        case ENV1_ATTACK_SYNCED_3_4:
            time = 3*bar/4;
            break;
        case ENV1_ATTACK_SYNCED_4_4:
            time = 4*bar/4;
            break;
        case ENV1_ATTACK_SYNCED_5_4:
            time = 5*bar/4;
            break;
        case ENV1_ATTACK_SYNCED_3_2:
            time = 3*bar/2;
            break;
        case ENV1_ATTACK_SYNCED_7_4:
            time = 7*bar/4;
            break;
        case ENV1_ATTACK_SYNCED_8_4:
            time = 8*bar/4;
            break;
        case ENV1_ATTACK_SYNCED_12_4:
            time = 12*bar/4;
            break;
        case ENV1_ATTACK_SYNCED_16_4:
            time = 16*bar/4;
            break;
        case ENV1_ATTACK_SYNCED_32_4:
            time = 32*bar/4;
            break;
    }
    return time;
}
*/

inline void envelope_t::get_time_values(void) {
    for (int i = 0; i < 4; i++) {
        time_values[i] = 0.0;
    }
    if (properties_time_mode) {
        //time_values[0] = get_time_synced(properties_time_1_synced);
        //time_values[1] = get_time_synced(properties_time_2_synced);
        //time_values[2] = get_time_synced(properties_time_3_synced);
    }
    else {
        time_values[0] = properties_time_1_value;
        time_values[1] = properties_time_2_value;
        time_values[2] = properties_time_3_value;
    }
    for (int i = properties_end_stage_value; i < 4; i++) {
        time_values[i] = 0.0;
    }
}

inline TJBox_Float32 envelope_t::end_time_lookup(void) {
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < NUM_STAGES; i++) {
		end_time += time_values[i];
		if (now < end_time) {
			return end_time;
		}
	}
	return end_time;
}

inline TJBox_Float32 envelope_t::end_time_lookup(int stage) {
    if (stage == 0) {
        return 0.0;
    }
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < NUM_STAGES; i++) {
		end_time += time_values[i];
		if (stage == i+1) {
			return end_time;
		}
	}
	return end_time;
}

inline TJBox_Float32 envelope_t::start_time_lookup(void) {
	TJBox_Float32 start_time = 0.0;
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < NUM_STAGES; i++) {
		end_time += time_values[i];
		if (now < end_time) {
			return start_time;
		}
		start_time = end_time;
	}
	return 0.0;
}

inline TJBox_Float32 envelope_t::start_time_lookup(int stage) {
	TJBox_Float32 start_time = 0.0;
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < NUM_STAGES; i++) {
		end_time += time_values[i];
		if (stage == i+1) {
			return start_time;
		}
		start_time = end_time;
	}
	return 0.0;
}

inline int envelope_t::stage_lookup() {
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < NUM_STAGES; i++) {
		end_time += time_values[i];
		if (now < end_time) {
			return i+1;
		}
	}
	return NUM_STAGES;
}

inline TJBox_Float32 envelope_t::start_level_lookup(int stage) {
	switch (stage) {
		case 4:
			return 100*properties_level_3;
		case 3:
			return 100*properties_level_2;
		case 2:
			return 100*properties_level_1;
		case 1:
			return 100*properties_level_0;
	}
	return 0.0;
}

inline TJBox_Float32 envelope_t::finish_level_lookup(int stage) {
	TJBox_Float32 finish_levels[NUM_STAGES+1];
    finish_levels[0] = 100*properties_level_0;
	finish_levels[1] = 100*properties_level_1;
	finish_levels[2] = 100*properties_level_2;
	finish_levels[3] = 100*properties_level_3;
	return finish_levels[stage];
}

inline TJBox_Float32 envelope_t::waveform_lookup(TJBox_Float32 sustain_level, TJBox_Float32 init_level) {
	TJBox_Float32 value = 0.0;
	TJBox_Float32 start_time = 0.0;
	TJBox_Float32 end_time = 0.0;
	TJBox_Float32 start_level = 0.0;
	TJBox_Float32 end_level = 0.0;
	TJBox_Float32 curve = 0;
	bool found = false;
	// try stage 1
	start_time = end_time;
	end_time += time_values[0];
	if (init_level != -1) {
		start_level = init_level;
	}
	else {
		start_level = start_level_lookup(1);
	}
	end_level = 100*properties_level_1;
	if (!found && now < end_time) {
		// stage 1
		curve = properties_curve_1_value;
		found = true;
	}
	else if (!found) {
		// try stage 2
		start_time = end_time;
		end_time += time_values[1];
		if (sustain_level >= 0 && properties_sustain_stage_value == 1 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
			start_level = sustain_level;
		}
		else {
			start_level = start_level_lookup(2);
		}
		end_level = 100*properties_level_2;
	}
	if (!found && now < end_time) {
		// stage 2
		curve = properties_curve_2_value;
		found = true;
	}
	else if (!found) {
		// try stage 3
		start_time = end_time;
		end_time += time_values[2];
		if (sustain_level >= 0 && properties_sustain_stage_value == 2 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
			start_level = sustain_level;
		}
		else {
			start_level = start_level_lookup(3);
		}
		end_level = 100*properties_level_3;
	}
	if (!found && now < end_time) {
		// stage 3
		curve = properties_curve_3_value;
		//found = true;
	}
	else if (!found) {
		// beyond stage 3
		return 0.01f*end_level;
	}
	if (curve < 0.1 && curve > -0.1) {
		// linear curve
		value = 0.01f*(start_level + (end_level - start_level)*(now - start_time)/(end_time - start_time));
	}
	else if (curve < 0.0) {
		// down curve
		TJBox_Float32 c = -0.2f*curve;
		TJBox_Float32 exp_c;
		//bool curve_change = false;
		if (curve == curve_prev) {
			exp_c = exp_c_prev;
		}
		else {
			exp_c = expf(c);
			exp_c_prev = exp_c;
			curve_prev = curve;
			//curve_change = true;
		}
		//if (true || start_time != start_time_prev || exp_opt == 0.0 || curve_change) {
			TJBox_Float32 t = now - start_time;
			exp_opt = expf(t*c/(end_time - start_time));
			start_time_prev = start_time;
		//}
		//else {
		//	// mathworld.wolfram.com/ExponentialGrowth.html
		//	TJBox_Float32 lambda = c/(end_time - start_time);
		//	TJBox_Float32 dt = now - now_prev;
		//	TJBox_Float32 dN = lambda*exp_opt*dt;
		//	exp_opt += dN;
		//}
		value = 0.01f*(start_level + (end_level - start_level)*(exp_opt - 1.0f)/(exp_c - 1.0f));
		now_prev = now;
	}
	else {
		// up curve
		TJBox_Float32 c = 0.2f*curve;
		TJBox_Float32 exp_neg_c;
		//bool curve_change = false;
		if (curve == curve_prev) {
			exp_neg_c = exp_neg_c_prev;
		}
		else {
			exp_neg_c = expf(-c);
			exp_neg_c_prev = exp_neg_c;
			curve_prev = curve;
			//curve_change = true;
		}
		//if (true || start_time != start_time_prev || exp_opt == 0.0 || curve_change) {
			TJBox_Float32 t = now - start_time;
			exp_opt = expf(-t*c/(end_time - start_time));
			start_time_prev = start_time;
		//}
		//else {
		//	// mathworld.wolfram.com/ExponentialGrowth.html
		//	TJBox_Float32 lambda = -c/(end_time - start_time);
		//	TJBox_Float32 dt = now - now_prev;
		//	TJBox_Float32 dN = lambda*exp_opt*dt;
		//	exp_opt += dN;
		//}
		TJBox_Float32 end_val = exp_neg_c;
		value = 0.01f*(end_level + (start_level - end_level)*(exp_opt - end_val)/(1.0f - end_val));
		now_prev = now;
	}
	return value;
}

void envelope_t::update(bool held) {
    if (id == ID_ENV1 && (!held || properties->gate == GATE_RETRIGGER)) {
        my_init_level = 100*output;
        phase = 0;
        now = 0.0;
        properties_counter = 0;
        cur_stage_number = 1;
        cur_stage_fraction = 0;
    }
    if (id == ID_ENV2 && (!held || properties->gate == GATE_RETRIGGER)) {
        my_init_level = 100*output;
        phase = 0;
        now = 0.0;
        properties_counter = 0;
        cur_stage_number = 1;
        cur_stage_fraction = 0;
    }
}

void envelope_t::copy(envelope_t *prev) {
    phase = prev->phase;
    now = prev->now;
    cur_stage_number = prev->cur_stage_number;
    cur_stage_fraction = prev->cur_stage_fraction;
    my_init_level = prev->my_init_level;
    next_init_level = prev->next_init_level;
    my_sustain_level = prev->my_sustain_level;
    properties_counter = 0;
    waveform_counter = 0;
    waveform = prev->waveform;
    output = prev->output;
    output_filtered = prev->output_filtered;
}

void envelope_t::reset(void) {
    waveform_counter = 0;
    output = 0.0;
    my_init_level = 0.0;
    phase = 0;
    now = 0.0;
    properties_counter = 0;
    cur_stage_number = 1;
    cur_stage_fraction = 0.0;
}

void envelope_t::reset_random(void) {
    my_rand->seed(id);
}

TJBox_Float32 envelope_t::tick(bool held, int ext_divider, int waveform_divider) {
    if (waveform_counter == 0) {
        waveform_counter = waveform_divider;
        waveform_counter--;
    }
    else {
        waveform_counter--;
		if (my_fabs(*(int*)&output_filtered - *(int*)&output) > 300) {
			if (output_filtered < 1e-12 && output == 0) {
				output_filtered = 0.0;
			}
			output_filtered = iir_new_amount*output + (1.0f - iir_new_amount)*output_filtered;
			next_init_level = 50*(output_filtered + 1.0f);
		}
		return output_filtered;
    }
    if (properties_counter == 0) {
        properties_counter = ENV_PROPERTIES_DIVIDER;
        properties_counter--;
		refresh_properties();
	}
    else {
        properties_counter--;
	}
	get_time_values();
	TJBox_Float32 total_time = 0.0;
    TJBox_Float32 loop_time = 0.0;
    if ((false) /*properties_loop_mode == ENV1_MODE_SELECTION_LOOP_AD*/) {
        for (int i = properties_loop_start; i < properties_loop_end-1; i++) {
            loop_time += time_values[i];
        }
    }
    else {
        for (int i = properties_loop_start; i < properties_loop_end; i++) {
            loop_time += time_values[i];
        }
    }
    for (int i = 0; i < NUM_STAGES; i++) {
        total_time += time_values[i];
    }
    TJBox_Float32 incr = (TJBox_Float32)waveform_divider*ext_divider/INTERNAL_SAMPLE_RATE;
    TJBox_Float32 sustain_end_time = end_time_lookup(properties_sustain_stage_value);
    // calculate stage fraction
    TJBox_Float32 cur_stage_start = start_time_lookup(cur_stage_number);
    TJBox_Float32 cur_stage_end = end_time_lookup(cur_stage_number);
    // Stage fraction correction due to changing times
    now = cur_stage_start + cur_stage_fraction*(cur_stage_end - cur_stage_start);
    bool held_or_sust = held || (properties->sustain_with_cv > 0.5f);
    if ((false) /*properties_loop_mode == ENV1_MODE_SELECTION_LOOP_AD && held_or_sust*/) {
        phase = 0;
        // loop AD
        if (loop_time > 0.0) {
            // looping
            waveform = waveform_lookup();
            now += incr;
            while (now > loop_time) {
                now -= loop_time;
            }
        }
        else {
            waveform = 0.0;
        }
        my_sustain_level = 100*waveform;
    }
    else if ((false) /*properties_loop_mode == ENV1_MODE_SELECTION_LOOP_ADR || properties_loop_mode == ENV1_MODE_SELECTION_LOOP_S*/) {
        phase = 0;
        // loop all
        if (loop_time > 0.0) {
            // looping
            waveform = waveform_lookup();
            now += incr;
            while (now > loop_time) {
                now -= loop_time;
            }
        }
        else {
            waveform = 0.0;
        }
    }
    else if (phase == 0 && held_or_sust) {
		// key down phase
		waveform = waveform_lookup(-1, my_init_level);
		my_sustain_level = 100*waveform;
		//WriteDebug("held: %f, %f, %f\n", waveform, nows[me], total_time);
		now += incr;
        //NSLog(@"BlamVST %f, %f, %f, %f, %d\n", now, incr, waveform, sustain_end_time, phase);
		if (now > sustain_end_time) {
			now = sustain_end_time;
			phase = 1;
		}
	}
	else if (phase == 1 && held_or_sust) {
		// sustain phase
        waveform = 0.01f*finish_level_lookup(properties_sustain_stage_value);
		my_sustain_level = 100*waveform;
        //NSLog(@"BlamVST %f, %f, %f, %f, %f, %d\n", now, incr, waveform, sustain_end_time, my_sustain_level, phase);
    }
    else if (phase < 3) {
        phase = 2;
        if (now < sustain_end_time) {
            now = sustain_end_time;
        }
        // release phase
        waveform = waveform_lookup(my_sustain_level);
        now += incr;
        if (now > total_time) {
            phase = 3;
        }
    }
	else if (phase == 3) {
		waveform = 0.01f*finish_level_lookup(properties_end_stage_value);
		//if (id >= ID_AMP1) {
		//	waveform = 0.0f;
		//}
		if (waveform_divider == 1) {
			phase = 4;
		}
		else {
			TJBox_Float32 output_check = waveform;
			if (my_fabs(*(int*)&output_filtered - *(int*)&output_check) <= 300) {
				phase = 4;
			}
		}
	}
	else if (phase == 4) {
		waveform = 0.01f*finish_level_lookup(properties_end_stage_value);
		//if (id >= ID_AMP1) {
		//	waveform = 0.0f;
		//}
	}

	// calculate stage fraction
	TJBox_Float32 stage_start = start_time_lookup();
	TJBox_Float32 stage_end = end_time_lookup();
    cur_stage_fraction = 0.0;
    if (stage_end != stage_start) {
        cur_stage_fraction = (now - stage_start)/(stage_end - stage_start);
    }
	cur_stage_number = stage_lookup();
   
	output = waveform;
    
	//if (mode == MODE_AMP) {
	//	WriteDebug("output: %.16f, now: %f, phase: %d, stage: %d\n", output, now, phase, stage_number);
	//}
	if (waveform_divider == 1) {
		next_init_level = 50*(output + 1.0f);
		return output;
	}
	else {
		if (my_fabs(*(int*)&output_filtered - *(int*)&output) > 300) {
			if (output_filtered < 1e-12 && output == 0) {
				output_filtered = 0.0;
			}
			output_filtered = iir_new_amount*output + (1.0f - iir_new_amount)*output_filtered;
			next_init_level = 50*(output_filtered + 1.0f);
		}
		return output_filtered;
	}
}
