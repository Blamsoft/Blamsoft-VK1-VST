#include "JukeboxTypes.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <Accelerate/Accelerate.h>
#include "properties.h"
#include "outputs.h"
#include "simd.h"
#include "dsp.h"
#include "oscillator_table.h"
#include "wavetables.h"
#include "circular_simd.h"
#include "oversample_simd.h"
#include "oscillators.h"
#include "circular.h"
#include "oversample.h"
#include "envelope.h"
#include "resample_simd.h"
#include "tanh.h"

#import <AudioToolbox/AudioToolbox.h>

#define my_fmax(a, b) (((a) > (b)) ? (a) : (b))
#define my_fmin(a, b) (((a) < (b)) ? (a) : (b))
#define my_fabs(a) (((a) < 0) ? -(a) : (a)) 
#define midi_to_freq(midiNum) properties->master_tune_value*pow(2, (midiNum-69.0)/12.0)

const TJBox_Float32 kJBox_SilentThreshold = ((TJBox_Float32)2.0e-8f);

vcf_lp_t::vcf_lp_t(void) : g(0.0), y_a(0.0), y_b(0.0), y_c(0.0), y_d(0.0), y_a_prev(0.0), y_b_prev(0.0), y_c_prev(0.0),y_d_prev(0.0),
	tanh_y_a(0.0), tanh_y_b(0.0), tanh_y_c(0.0), tanh_y_d(0.0),
    mult_0(0.0), mult_1(0.0), mult_2(0.0), mult_3(0.0), mult_4(0.0), alpha(0.0), alpha_4(0.0),
	freq_prev(0.0), res_prev(0.0),
	k(0.0), p(0.0), c(0.0), y(0.0) {
	lp_pole_1 = new pirkle_pole_lp_t();
	lp_pole_2 = new pirkle_pole_lp_t();
	lp_pole_3 = new pirkle_pole_lp_t();
	lp_pole_4 = new pirkle_pole_lp_t();
	in_samples = new circular_buffer_t();
	up_samples = new circular_buffer_t();
    filt_samples = new circular_buffer_t();
    out_samples = new circular_buffer_t();
    oversampler = new oversample_t();
}

vcf_lp_t::~vcf_lp_t() {
    delete lp_pole_1;
    delete lp_pole_2;
    delete lp_pole_3;
    delete lp_pole_4;
    delete in_samples;
    delete up_samples;
    delete filt_samples;
    delete out_samples;
    delete oversampler;
}

void vcf_lp_t::reset(void) {
	freq_prev = 0.0;
    res_prev = -1.0;
}

inline double pow2(double x) {
    return x*x;
}

inline double vcf_lp_t::lp1_tick(int circuit, int system_sample_rate, double freq, double res, double comp, double input) {
    return tick(false, 1, circuit, system_sample_rate, freq, res, comp, input);
}

inline double vcf_lp_t::lp2_tick(int circuit, int system_sample_rate, double freq, double res, double comp, double input) {
    return tick(false, 2, circuit, system_sample_rate, freq, res, comp, input);
}

inline double vcf_lp_t::lp3_tick(int circuit, int system_sample_rate, double freq, double res, double comp, double input) {
    return tick(false, 3, circuit, system_sample_rate, freq, res, comp, input);
}

inline double vcf_lp_t::lp4_tick(int circuit, int system_sample_rate, double freq, double res, double comp, double input) {
    return tick(false, 4, circuit, system_sample_rate, freq, res, comp, input);
}

inline double vcf_lp_t::tick(bool high_pass, int poles, int circuit, int system_sample_rate, double freq, double res, double comp, double input) {
    int oversample_factor = 4;
    double output = 0.0;
    if (circuit == FILTER_CIRCUIT_STANDARD || circuit > FILTER_CIRCUIT_BYPASS) {
        res *= 1.1;
    }
    else if (circuit == FILTER_CIRCUIT_HQ) {
        res *= 1.1;
    }
    if (res != res_prev || freq != freq_prev) {
        k = 4.2*0.1*res;
        mult_0 = 1.0/(1.0 + k*alpha_4);
        res_prev = res;
    }
    input *= 1.15;
    double k_drive = 1.0;
    if (circuit == FILTER_CIRCUIT_DRIVE_I) {
        input *= 2;
        input *= 2;
        k_drive = 1.2;
    }
    else if (circuit == FILTER_CIRCUIT_DRIVE_II) {
        input *= 2;
        input *= 5;
        k_drive = 1.5;
    }
    else if (circuit == FILTER_CIRCUIT_DRIVE_III) {
        input *= 2;
        input *= 10;
        k_drive = 2.0;
    }
    if (circuit == FILTER_CIRCUIT_STANDARD || circuit > FILTER_CIRCUIT_BYPASS) {
        // calculate g
        if (freq != freq_prev) {
            //g = 1.0 - exp(-2.0*PI*freq/(oversample_factor*system_sample_rate));
            
            TJBox_Float32 T = 1.0f/(oversample_factor*system_sample_rate);
            double omega_d = 2*PI*freq;
            double omega_a = (2.0/T)*tan(omega_d*T/2.0);
            double g = omega_a*T/2;
            double one_over_1_plus_g = 1.0/(1.0 + g);
            alpha = g*one_over_1_plus_g;
            double alpha_2 = alpha*alpha;
            double alpha_3 = alpha_2*alpha;
            alpha_4 = alpha_3*alpha;
            mult_4 = one_over_1_plus_g ;
            mult_3 = alpha*one_over_1_plus_g ;
            mult_2 = alpha_2*one_over_1_plus_g ;
            mult_1 = alpha_3*one_over_1_plus_g ;
            mult_0 = 1.0/(1.0 + k*alpha_4);
            
            freq_prev = freq;
        }
        // start self-oscillation
        input += 0.0001;
        // upsample
        in_samples->pushSample(input);
        oversampler->upsample(in_samples, up_samples, oversample_factor);
        // filter
        const double divider = 0.77;
        while (up_samples->offset() > 0) {
            double input_up = up_samples->popSample();
            
            /*
            double tanh_x = tanh((input_up - k_drive*k*0.5*(y_d + y_d_prev))/divider);
            y_a += divider*g*(tanh_x - tanh_y_a);
            tanh_y_a = tanh(y_a/divider);
            y_b += divider*g*(tanh_y_a - tanh_y_b);
            tanh_y_b = tanh(y_b/divider);
            y_c += divider*g*(tanh_y_b - tanh_y_c);
            tanh_y_c = tanh(y_c/divider);
            y_d_prev = y_d;
            y_d += divider*g*(tanh_y_c - tanh_y_d);
            tanh_y_d = tanh(y_d/divider);
            */
            
            double sum_l = mult_1*lp_pole_1->s_n + mult_2*lp_pole_2->s_n + mult_3*lp_pole_3->s_n + mult_4*lp_pole_4->s_n;
            double u_n = (input_up - k_drive*k*sum_l)*mult_0;
            double x = divider*tanh(u_n/divider);
            y_a = lp_pole_1->tick(alpha, x);
            y_b = lp_pole_2->tick(alpha, y_a);
            y_c = lp_pole_3->tick(alpha, y_b);
            y_d = lp_pole_4->tick(alpha, y_c);
            
            if (high_pass == true) {
                if (poles == 1) {
                    filt_samples->pushSample(input - y_a);
                }
                else if (poles == 2) {
                    filt_samples->pushSample(input - 2*y_a + y_b);
                }
                else if (poles == 3) {
                    filt_samples->pushSample(input - 3*y_a + 3*y_b - y_c);
                }
                else if (poles == 4) {
                    filt_samples->pushSample(input - 4*y_a + 6*y_b - 4*y_c + y_d);
                }
            }
            else {
                if (poles == 1) {
                    filt_samples->pushSample(y_a);
                }
                else if (poles == 2) {
                    filt_samples->pushSample(y_b);
                }
                else if (poles == 3) {
                    filt_samples->pushSample(y_c);
                }
                else if (poles == 4) {
                    filt_samples->pushSample(y_d);
                }
            }
        }
        // downsample
        oversampler->downsample(filt_samples, out_samples, oversample_factor);
        output = out_samples->popSample();
    }
    else if (circuit == FILTER_CIRCUIT_HQ) {
        // calculate g
        if (freq != freq_prev) {
            double omega_d = 2*PI*freq;
            double T = 1.0f/(oversample_factor*system_sample_rate);
            double omega_a = (2.0/T)*tan(omega_d*T/2.0);
            g = omega_a*T;
            freq_prev = freq;
        }
        // start self-oscillation
        input += 0.0001;
        // upsample
        in_samples->pushSample(input);
        oversampler->upsample(in_samples, up_samples, oversample_factor);
        // filter
        const double divider = 0.8;
        while (up_samples->offset() > 0) {
            double input_up = up_samples->popSample();
            //while (1) {
            for (int i = 0; i < 10; i++) {
                double x = input_up - k_drive*k*0.5*(y_d + y_d_prev);
                double tanh_x_centered = divider*tanh(x/divider);
                double tanh_y_a_centered = divider*tanh(0.5*(y_a + y_a_prev)/divider);
                double tanh_y_b_centered = divider*tanh(0.5*(y_b + y_b_prev)/divider);
                double tanh_y_c_centered = divider*tanh(0.5*(y_c + y_c_prev)/divider);
                double tanh_y_d_centered = divider*tanh(0.5*(y_d + y_d_prev)/divider);
                
                double error_common1 = y_d_prev - y_d + g*(tanh_y_c_centered - tanh_y_d_centered);
                double error_common2 = y_c_prev - y_c + g*(tanh_y_b_centered - tanh_y_c_centered);
                double error_common3 = y_b_prev - y_b + g*(tanh_y_a_centered - tanh_y_b_centered);
                double error_common4 = y_a_prev - y_a + g*(tanh_x_centered - tanh_y_a_centered);
                double step_common2 = pow2(error_common1) + pow2(error_common2) + pow2(error_common3) + pow2(error_common4);
                double step_common1 = 1.0/(4.0*step_common2);
                double step_common3 = 2*step_common1*step_common2;
                
                double error_total = step_common2;
                if (error_total < 1e-16) {
                    break;
                }
                
                double step_a = error_common4*step_common3;
                double step_b = error_common3*step_common3;
                double step_c = error_common2*step_common3;
                double step_d = error_common1*step_common3;
                
                y_a += step_a;
                y_b += step_b;
                y_c += step_c;
                y_d += step_d;
            }
            if (high_pass == true) {
                if (poles == 1) {
                    filt_samples->pushSample(input - y_a);
                }
                else if (poles == 2) {
                    filt_samples->pushSample(input - 2*y_a + y_b);
                }
                else if (poles == 3) {
                    filt_samples->pushSample(input - 3*y_a + 3*y_b - y_c);
                }
                else if (poles == 4) {
                    filt_samples->pushSample(input - 4*y_a + 6*y_b - 4*y_c + y_d);
                }
            }
            else {
                if (poles == 1) {
                    filt_samples->pushSample(y_a);
                }
                else if (poles == 2) {
                    filt_samples->pushSample(y_b);
                }
                else if (poles == 3) {
                    filt_samples->pushSample(y_c);
                }
                else if (poles == 4) {
                    filt_samples->pushSample(y_d);
                }
            }
            
            double y_a_next = 2.0*y_a - y_a_prev;
            double y_b_next = 2.0*y_b - y_b_prev;
            double y_c_next = 2.0*y_c - y_c_prev;
            double y_d_next = 2.0*y_d - y_d_prev;
            
            y_a_prev = y_a;
            y_b_prev = y_b;
            y_c_prev = y_c;
            y_d_prev = y_d;
            
            y_a = y_a_next;
            y_b = y_b_next;
            y_c = y_c_next;
            y_d = y_d_next;
        }
        // downsample
        oversampler->downsample(filt_samples, out_samples, oversample_factor);
        output = out_samples->popSample();
    }
    if (circuit == FILTER_CIRCUIT_DRIVE_I) {
        output /= 2;
        output /= 1.8;
    }
    else if (circuit == FILTER_CIRCUIT_DRIVE_II) {
        output /= 2;
        output /= 2.7;
    }
    else if (circuit == FILTER_CIRCUIT_DRIVE_III) {
        output /= 2;
        output /= 3.6;
    }
    return output*(1.0 + 2.0*0.01*comp*res);
}

inline double vcf_hp_t::hp1_tick(int circuit, int system_sample_rate, double freq, double input) {
    return vcf->tick(true, 1, circuit, system_sample_rate, freq, 0.0, 0.0, input);
}

inline double vcf_hp_t::hp2_tick(int circuit, int system_sample_rate, double freq, double input) {
    return vcf->tick(true, 2, circuit, system_sample_rate, freq, 0.0, 0.0, input);
}

inline double vcf_hp_t::hp3_tick(int circuit, int system_sample_rate, double freq, double input) {
    return vcf->tick(true, 3, circuit, system_sample_rate, freq, 0.0, 0.0, input);
}

inline double vcf_hp_t::hp4_tick(int circuit, int system_sample_rate, double freq, double input) {
    return vcf->tick(true, 4, circuit, system_sample_rate, freq, 0.0, 0.0, input);
}

inline double dsp_t::filter_tick(double mixed_sample, double cur_filt_env, int channel, bool mono) {
	if (properties->filter_circuit == FILTER_CIRCUIT_BYPASS) {
		return mixed_sample;
	}
	double filtered = 0.0;
	double resonated = 0.0;
	// cutoff
	double cutoff_note = cutoff_note_opt;
	if (properties->cutoff_value != cutoff_value_prev) {
		cutoff_note = 69.0 + 12.0*log(properties->cutoff_value/properties->master_tune_value)/log(2.0);
		cutoff_note_opt = cutoff_note;
		cutoff_value_prev = properties->cutoff_value;
	}
	cutoff_note += properties->kb_cont_amount_filtered*(midiNumGlide - 64);
	cutoff_note += cur_filt_env*12*(7.0/5.0)*properties->filter_amount_value;
	if (properties->mw_destination == MW_DESTINATION_FILTER) {
		cutoff_note += 36*mw_bus_tick();
	}
	if (properties->on_destination == ON_DESTINATION_FILTER) {
		cutoff_note += 36*on_bus_tick();
	}
	cutoff_note = cutoffNotePole->tick(INTERNAL_SAMPLE_RATE, cutoff_note, 0.8);
	double cutoff_processed = cutoff_processed_prev;
	if (cutoff_note != cutoff_note_prev) {
		cutoff_processed = midi_to_freq(cutoff_note);
		cutoff_processed_prev = cutoff_processed;
		cutoff_note_prev = cutoff_note;
	}
    double lp_freq = cutoff_processed;;
    if (lp_freq > LP_CUTOFF_MAX) {
        lp_freq = LP_CUTOFF_MAX;
    }
    else if (lp_freq < LP_CUTOFF_MIN) {
        lp_freq = LP_CUTOFF_MIN;
    }
    //if (properties->filter_circuit == FILTER_CIRCUIT_STANDARD || properties->filter_circuit > FILTER_CIRCUIT_BYPASS) {
    //    lp_freq *= 1.0 - 0.00001*0.68*lp_freq;
    //}
	double lp_freq_with_spacing = lp_freq;
	double spacing_value = properties->spacing_value;
	if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == MW_PGM_DEST_SPACING) {
		spacing_value += 2.5*mw_bus_tick();
	}
	if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_SPACING) {
		spacing_value += 2.5*on_bus_tick();
	}
	spacing_value = spacingPole->tick(INTERNAL_SAMPLE_RATE, spacing_value, 0.99);
	if (properties->mode == MODE_DUAL_LP && channel == left_channel) {
		double lp_octave_offset = spacing_value;
		if (lp_octave_offset != lp_octave_offset_prev) {
			lp_octave_offset_mult = pow(2, lp_octave_offset);
			lp_octave_offset_prev = lp_octave_offset;
		}
		lp_freq_with_spacing *= lp_octave_offset_mult;
	}
	if (lp_freq_with_spacing > LP_CUTOFF_MAX) {
		lp_freq_with_spacing = LP_CUTOFF_MAX;
	}
	else if (lp_freq_with_spacing < LP_CUTOFF_MIN) {
		lp_freq_with_spacing = LP_CUTOFF_MIN;
	}
	// resonance
	double resonance_value = properties->resonance_value; 
	if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == MW_PGM_DEST_RESONANCE) {
		resonance_value += 10*mw_bus_tick();
		if (resonance_value > 10.0) {
			resonance_value = 10.0;
		}
		else if (resonance_value < 0.0) {
			resonance_value = 0.0;
		}
	}
	if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_RESONANCE) {
		resonance_value += 10*on_bus_tick();
		if (resonance_value > 10.0) {
			resonance_value = 10.0;
		}
		else if (resonance_value < 0.0) {
			resonance_value = 0.0;
		}
	}
	// lowpass
	switch (properties->lp_poles) {
		case LP_POLES_1 :
			filtered = vcf_lp[channel]->lp1_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq_with_spacing, resonance_value, properties->resonance_compensation_value, mixed_sample);
			break;
		case LP_POLES_2 :
			filtered = vcf_lp[channel]->lp2_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq_with_spacing, resonance_value, properties->resonance_compensation_value, mixed_sample);
			break;
		case LP_POLES_3 :
			filtered = vcf_lp[channel]->lp3_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq_with_spacing, resonance_value, properties->resonance_compensation_value, mixed_sample);
			break;
		case LP_POLES_4 :
			filtered = vcf_lp[channel]->lp4_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq_with_spacing, resonance_value, properties->resonance_compensation_value, mixed_sample);
			break;
	}
	resonated = resonator[channel]->tick(INTERNAL_SAMPLE_RATE, resonance_value, 1.04*lp_freq_with_spacing);
	if (properties->mode == MODE_DUAL_LP && channel == left_channel && mono) {
		filtered *= 0.5;
		switch (properties->lp_poles) {
			case LP_POLES_1 :
				filtered += 0.5*vcf_lp[right_channel]->lp1_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq, resonance_value, properties->resonance_compensation_value, mixed_sample);
				break;
			case LP_POLES_2 :
				filtered += 0.5*vcf_lp[right_channel]->lp2_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq, resonance_value, properties->resonance_compensation_value, mixed_sample);
				break;
			case LP_POLES_3 :
				filtered += 0.5*vcf_lp[right_channel]->lp3_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq, resonance_value, properties->resonance_compensation_value, mixed_sample);
				break;
			case LP_POLES_4 :
				filtered += 0.5*vcf_lp[right_channel]->lp4_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, lp_freq, resonance_value, properties->resonance_compensation_value, mixed_sample);
				break;
		}
		resonated *= 1.0;
		resonated += 1.0*resonator[right_channel]->tick(INTERNAL_SAMPLE_RATE, resonance_value, 1.02*lp_freq);
	}
	// highpass
	if (properties->mode == MODE_HP_LP) {
		double hp_octave_offset = spacing_value - 4;
		double hp_freq_with_spacing = cutoff_processed;
		hp_freq_with_spacing *= pow(2, hp_octave_offset);
		if (hp_freq_with_spacing > HP_CUTOFF_MAX) {
			hp_freq_with_spacing = HP_CUTOFF_MAX;
		}
		else if (hp_freq_with_spacing < HP_CUTOFF_MIN) {
			hp_freq_with_spacing = HP_CUTOFF_MIN;
		}
		switch (properties->hp_poles) {
			case HP_POLES_1 :
				filtered = vcf_hp[channel]->hp1_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, hp_freq_with_spacing, filtered);
				break;
			case HP_POLES_2 :
				filtered = vcf_hp[channel]->hp2_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, hp_freq_with_spacing, filtered);
				break;
			case HP_POLES_3 :
				filtered = vcf_hp[channel]->hp3_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, hp_freq_with_spacing, filtered);
				break;
			case HP_POLES_4 :
				filtered = vcf_hp[channel]->hp4_tick(properties->filter_circuit, INTERNAL_SAMPLE_RATE, hp_freq_with_spacing, filtered);
				break;
		}
	}
	return filtered;
}

inline double dsp_t::master_volume_tick(void) {
	double master_volume_filtered = properties->master_volume_filtered;
	bool modulation = false;
	if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == ON_PGM_DEST_MASTER_VOL) {
		master_volume_filtered += mw_bus_tick();
		if (master_volume_filtered > 1.0) {
			master_volume_filtered = 1.0;
		}
		else if (master_volume_filtered < 0.0) {
			master_volume_filtered = 0.0;
		}
		modulation = true;
	}
	if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_MASTER_VOL) {
		master_volume_filtered += on_bus_tick();
		if (master_volume_filtered > 1.0) {
			master_volume_filtered = 1.0;
		}
		else if (master_volume_filtered < 0.0) {
			master_volume_filtered = 0.0;
		}
		modulation = true;
	}
	if (modulation) {
		master_volume_filtered = volPole->tick(INTERNAL_SAMPLE_RATE, master_volume_filtered, 0.99);
	}
	return master_volume_filtered*master_volume_filtered*master_volume_filtered;
}

inline double dsp_t::osc1_tick(void) {
	if (osc1Ticked) {
		return osc1Output;
	}
    if (!oscWavesTicked) {
        oscWaves = oscillators->tick();
        oscWavesTicked = true;
    }
    /*
	if (properties->three_one_fm) {
        double osc3 = osc3_tick();
        if (properties->three_frequency) {
			if (osc3 > 0) {
				osc1Freq += 1.72*osc1Freq*osc3;
			}
			else {
				osc1Freq += 0.8*osc1Freq*osc3;
			}
		}
		else {
            const double osc3_bias_offset[6] = { 5.0, 4.5, 4.45, 4.55, 4.4, 4.4 };
            const double osc3_bias_slope[6] = { 9.2, 5.4, 5.8, 4.8, 4.1, 4.8 };
            osc1Freq += 1.72*osc1Freq*(osc3 - 0.05 - 0.8*properties->osc2_freq_normal_value/7 + 0.0001*properties->kb_cont_amount_value*midiNumGlide);
            //osc1Freq += 1.72*osc1Freq*(osc3 - 0.05 - 0.8*osc3_bias_offset[properties->osc1_octave]/7 + 0.0001*osc3_bias_slope[properties->osc1_octave]*midiNumGlide);
		}
	}
    */
	if (osc1Freq > 15000) {
		//WriteDebug("OSC 1 Frequency Clip High: %f\n", osc1Freq);
		osc1Freq = 15000;
	}
	else if (osc1Freq < 8) {
		//WriteDebug("OSC 1 Frequency Clip Low: %f\n", osc1Freq);
		osc1Freq = 8;
	}
	else if (osc1Freq != osc1Freq) {
		//WriteDebug("OSC 1 Frequency Error: %f\n", osc1Freq);
		osc1Freq = 8;
	}
	double osc1_wave_filtered = properties->osc1_wave_filtered;
	if (properties->mw_destination == MW_DESTINATION_WAVE) {
		osc1_wave_filtered += mw_bus_tick();
		if (osc1_wave_filtered > 1.0) {
			osc1_wave_filtered = 1.0;
		}
		else if (osc1_wave_filtered < 0.0) {
			osc1_wave_filtered = 0.0;
		}
	}
	if (properties->on_destination == ON_DESTINATION_WAVE) {
		osc1_wave_filtered += on_bus_tick();
		if (osc1_wave_filtered > 1.0) {
			osc1_wave_filtered = 1.0;
		}
		else if (osc1_wave_filtered < 0.0) {
			osc1_wave_filtered = 0.0;
		}
	}
    oscillators->osc1_freq = (TJBox_Float32)osc1Freq;
    oscillators->osc1_wave_filtered = (TJBox_Float32)osc1_wave_filtered;
    osc1Output = oscWaves[OSC1];
	osc1Ticked  = true;
	return osc1Output;
}

inline double dsp_t::osc2_tick(void) {
	if (osc2Ticked) {
		return osc2Output;
	}
    if (!oscWavesTicked) {
        oscWaves = oscillators->tick();
        oscWavesTicked = true;
    }
	if (osc2Freq > 15000) {
		//WriteDebug("OSC 2 Frequency Clip High: %f\n", osc2Freq);
		osc2Freq = 15000;
	}
	else if (osc2Freq < 8) {
		//WriteDebug("OSC 2 Frequency Low High: %f\n", osc2Freq);
		osc2Freq = 8;
	}
	else if (osc2Freq != osc2Freq) {
		//WriteDebug("OSC 2 Frequency Error: %f\n", osc2Freq);
		osc2Freq = 8;
	}
	double osc2_wave_filtered = properties->osc2_wave_filtered;
	if (properties->mw_destination == MW_DESTINATION_WAVE) {
		osc2_wave_filtered += mw_bus_tick();
		if (osc2_wave_filtered > 1.0) {
			osc2_wave_filtered = 1.0;
		}
		else if (osc2_wave_filtered < 0.0) {
			osc2_wave_filtered = 0.0;
		}
	}
	if (properties->on_destination == ON_DESTINATION_WAVE) {
		osc2_wave_filtered += on_bus_tick();
		if (osc2_wave_filtered > 1.0) {
			osc2_wave_filtered = 1.0;
		}
		else if (osc2_wave_filtered < 0.0) {
			osc2_wave_filtered = 0.0;
		}
	}
    oscillators->osc2_freq = (TJBox_Float32)osc2Freq;
    oscillators->osc2_wave_filtered = (TJBox_Float32)osc2_wave_filtered;
    osc2Output = oscWaves[OSC2];
	osc2Ticked = true;
	return osc2Output;
}

inline double dsp_t::osc3_tick(void) {
	if (osc3Ticked) {
		return osc3Output;
	}
    if (!oscWavesTicked) {
        oscWaves = oscillators->tick();
        oscWavesTicked = true;
    }
	if (osc3Freq > 15000) {
		//WriteDebug("OSC 3 Frequency Clip High: %f\n", osc3Freq);
		osc3Freq = 15000;
	}
	else if (osc3Freq != osc3Freq) {
		//WriteDebug("OSC 3 Frequency Error: %f\n", osc3Freq);
		osc3Freq = 8;
	}
	double osc3_wave_filtered = properties->osc3_wave_filtered;
	if (properties->mw_destination == MW_DESTINATION_WAVE) {
		osc3_wave_filtered += mw_bus_tick();
		if (osc3_wave_filtered > 1.0) {
			osc3_wave_filtered = 1.0;
		}
		else if (osc3_wave_filtered < 0.0) {
			osc3_wave_filtered = 0.0;
		}
	}
	if (properties->on_destination == ON_DESTINATION_WAVE) {
		osc3_wave_filtered += on_bus_tick();
		if (osc3_wave_filtered > 1.0) {
			osc3_wave_filtered = 1.0;
		}
		else if (osc3_wave_filtered < 0.0) {
			osc3_wave_filtered = 0.0;
		}
	}
    oscillators->osc3_freq = (TJBox_Float32)osc3Freq;
    oscillators->osc3_wave_filtered = (TJBox_Float32)osc3_wave_filtered;
	osc3Output = oscWaves[OSC3];
	osc3Ticked  = true;
	return osc3Output;
}

inline double dsp_t::noise_tick(void) {
	double noise_osc;
	if (properties->noise_circuit == NOISE_CIRCUIT_CLASSIC) {
		int system_sample_rate = INTERNAL_SAMPLE_RATE;
		noise_osc = classicFilter->tick(system_sample_rate, 0, 1, 1, 2*PI*system_sample_rate/175.0, noise->tick());
		noise_osc = noiseDCBlocker->tick(system_sample_rate, 50, noise_osc);
		noise_osc *= 4.0;
	}
	else if (properties->noise_circuit == NOISE_CIRCUIT_PINK) {
		noise_osc = pinkFilter->tick(noise->tick());
		noise_osc *= 6.0;
	}
	else {
		noise_osc = noise->tick();
	}
	return noise_osc;
}

inline double dsp_t::filt_env_tick(void) {
    if (filtEnvTicked) {
        return filtEnvOutput;
    }
    if (properties->gate == GATE_ON) {
        if (properties->gate != gate_prev) {
            envelopes[ID_ENV1]->update(false);
        }
        if (my_counter % ENVELOPE_UPDATE_DIVIDER == 0) {
            filtEnvOutput = envelopes[ID_ENV1]->tick(true, ENVELOPE_UPDATE_DIVIDER, 1);
        }
    }
    else {
        if (my_counter % ENVELOPE_UPDATE_DIVIDER == 0) {
            filtEnvOutput = envelopes[ID_ENV1]->tick(curNote->isOn, ENVELOPE_UPDATE_DIVIDER, 1);
        }
    }
    filtEnvTicked = true;
    return filtEnvOutput;
}

inline double dsp_t::vol_env_tick(void) {
	if (volEnvTicked) {
		return volEnvOutput;
	}
    if (properties->gate == GATE_ON) {
        if (properties->gate != gate_prev) {
            envelopes[ID_ENV2]->update(false);
        }
        if (my_counter % ENVELOPE_UPDATE_DIVIDER == 0) {
            volEnvOutput = envelopes[ID_ENV2]->tick(true, ENVELOPE_UPDATE_DIVIDER, 1);
        }
    }
    else {
        if (my_counter % ENVELOPE_UPDATE_DIVIDER == 0) {
            volEnvOutput = envelopes[ID_ENV2]->tick(curNote->isOn, ENVELOPE_UPDATE_DIVIDER, 1);
        }
    }
	volEnvTicked = true;
	return volEnvOutput;
}

inline double dsp_t::mixer_tick(void) {
	double mix = 0.0;
    /*
	if (properties->external_on) {
		double external_mix_filtered = properties->external_mix_filtered;
		if (properties->mw_destination == MW_DESTINATION_PGM && properties->mw_pgm_dest == MW_PGM_DEST_EXT_AMT) {
			external_mix_filtered += mw_bus_tick();
			if (external_mix_filtered > 1.0) {
				external_mix_filtered = 1.0;
			}
			else if (external_mix_filtered < 0.0) {
				external_mix_filtered = 0.0;
			}
		}
		if (properties->on_destination == ON_DESTINATION_PGM && properties->on_pgm_dest == ON_PGM_DEST_EXT_AMT) {
			external_mix_filtered += on_bus_tick();
			if (external_mix_filtered > 1.0) {
				external_mix_filtered = 1.0;
			}
			else if (external_mix_filtered < 0.0) {
				external_mix_filtered = 0.0;
			}
		}
		mix += 8.0*external_mix_filtered*external_mix_filtered*external_mix_filtered*external_sample;
	}
    */
	if (properties->osc1_on) {
		if (properties->three_one_fm) {
			osc3_tick();
		}
		double osc1_mix_filtered = properties->osc1_mix_filtered;
		if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == MW_PGM_DEST_OSC_1_AMT) {
			osc1_mix_filtered += mw_bus_tick();
			if (osc1_mix_filtered > 1.0) {
				osc1_mix_filtered = 1.0;
			}
			else if (osc1_mix_filtered < 0.0) {
				osc1_mix_filtered = 0.0;
			}
		}
		if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_OSC_1_AMT) {
			osc1_mix_filtered += on_bus_tick();
			if (osc1_mix_filtered > 1.0) {
				osc1_mix_filtered = 1.0;
			}
			else if (osc1_mix_filtered < 0.0) {
				osc1_mix_filtered = 0.0;
			}
		}
		mix += 0.7*osc1_mix_filtered*osc1_mix_filtered*osc1_mix_filtered*osc1_tick();
	}
	if (properties->osc2_on) {
		if (properties->one_two_sync) {
            if (properties->three_one_fm) {
                osc3_tick();
            }
			osc1_tick();
		}
		double osc2_mix_filtered = properties->osc2_mix_filtered;
		if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == MW_PGM_DEST_OSC_2_AMT) {
			osc2_mix_filtered += mw_bus_tick();
			if (osc2_mix_filtered > 1.0) {
				osc2_mix_filtered = 1.0;
			}
			else if (osc2_mix_filtered < 0.0) {
				osc2_mix_filtered = 0.0;
			}
		}
		if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_OSC_2_AMT) {
			osc2_mix_filtered += on_bus_tick();
			if (osc2_mix_filtered > 1.0) {
				osc2_mix_filtered = 1.0;
			}
			else if (osc2_mix_filtered < 0.0) {
				osc2_mix_filtered = 0.0;
			}
		}
		mix += 0.7*osc2_mix_filtered*osc2_mix_filtered*osc2_mix_filtered*osc2_tick();
	}
	if (properties->osc3_on) {
		double osc3_mix_filtered = properties->osc3_mix_filtered;
		if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == MW_PGM_DEST_OSC_3_AMT) {
			osc3_mix_filtered += mw_bus_tick();
			if (osc3_mix_filtered > 1.0) {
				osc3_mix_filtered = 1.0;
			}
			else if (osc3_mix_filtered < 0.0) {
				osc3_mix_filtered = 0.0;
			}
		}
		if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_OSC_3_AMT) {
			osc3_mix_filtered += on_bus_tick();
			if (osc3_mix_filtered > 1.0) {
				osc3_mix_filtered = 1.0;
			}
			else if (osc3_mix_filtered < 0.0) {
				osc3_mix_filtered = 0.0;
			}
		}
		mix += 0.7*osc3_mix_filtered*osc3_mix_filtered*osc3_mix_filtered*osc3_tick();
	}
	if (properties->noise_on) {
		double noise_mix_filtered = properties->noise_mix_filtered;
		if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == MW_PGM_DEST_NOISE_AMT) {
			noise_mix_filtered += mw_bus_tick();
			if (noise_mix_filtered > 1.0) {
				noise_mix_filtered = 1.0;
			}
			else if (noise_mix_filtered < 0.0) {
				noise_mix_filtered = 0.0;
			}
		}
		if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_NOISE_AMT) {
			noise_mix_filtered += on_bus_tick();
			if (noise_mix_filtered > 1.0) {
				noise_mix_filtered = 1.0;
			}
			else if (noise_mix_filtered < 0.0) {
				noise_mix_filtered = 0.0;
			}
		}
		mix += 0.6*noise_mix_filtered*noise_mix_filtered*noise_mix_filtered*noise_tick();
	}
	if (mix != mix) {
		//WriteDebug("Mixer Error: %f\n", mix);
		return 0.0;
	}
	else if (mix > 5.0) {
		//WriteDebug("Mixer Clip High: %f\n", mix);
		mix = 5.0;
	}
	else if (mix < -5.0) {
		//WriteDebug("Mixer Clip Low: %f\n", mix);
		mix = -5.0;
	}
	return mix;
}

inline void dsp_t::update_freqs(void) {
	double glide = 10.0;
    if (properties->glide_on && properties->glide_rate_value > 0) {
        glide = 0.1*exp(-0.65*properties->glide_rate_value);
    }
	double diff = my_fabs(curNote->midiNum - midiNumGlide);
	double incr;
	if (diff < glide) {
		incr = diff;
	}
	else {
		incr = glide;
	}
	if (midiNumGlide < curNote->midiNum) {
		midiNumGlide += incr;
	}
	else {
		midiNumGlide -= incr;
	}
	// Stretch
	double stretchDiff = (midiNumGlide - 72);
	double osc1Note = 72 + stretchDiff*properties->osc1_stretch_value;
	double osc2Note = 72 + stretchDiff*properties->osc2_stretch_value;
	double osc3Note = 72 + stretchDiff*properties->osc3_stretch_value;
	if (properties->three_kb_control) {
		// not controlled
		osc3Note = 61;
	}
	// Octave
	osc1Note += 12*(properties->osc1_octave - 3);
	osc2Note += 12*(properties->osc2_octave - 3);
	osc3Note += 12*(properties->osc3_octave - 3);
	// Fine Tune
	osc1Note += properties->fine_tune_value;
	osc2Note += properties->fine_tune_value;
	osc3Note += properties->fine_tune_value;
	// Pitch Bend
	osc1Note += 2*(properties->pitch_bend_filtered - 0.5)*(properties->pitch_range + 1);
	osc2Note += 2*(properties->pitch_bend_filtered - 0.5)*(properties->pitch_range + 1);
	osc3Note += 2*(properties->pitch_bend_filtered - 0.5)*(properties->pitch_range + 1);
	// Frequency Switch
	if (properties->three_frequency) {
		osc3Note -= 72;
	}
	// Frequency Knob
	if (properties->osc2_freq_sensitivity == OSC2_FREQ_SENSITIVITY_FINE) {
		if (properties->one_two_sync) {
			osc2Note += 4.3*(properties->osc2_freq_sensitive_value + 4.6);
		}
		else {
			osc2Note += properties->osc2_freq_sensitive_value;
		}
	}
	else if (properties->osc2_freq_sensitivity == OSC2_FREQ_SENSITIVITY_SEMITONES) {
		if (properties->one_two_sync) {
			osc2Note += 4.3*(properties->osc2_freq_semitones_value + 4.6);
		}
		else {
			osc2Note += properties->osc2_freq_semitones_value;
		}
	}
    else {
        if (properties->one_two_sync) {
            osc2Note += 4.3*(properties->osc2_freq_normal_value + 4.6);
        }
        else {
            osc2Note += properties->osc2_freq_normal_value;
        }
    }
	if (properties->osc3_freq_sensitivity == OSC3_FREQ_SENSITIVITY_FINE) {
		if (properties->three_kb_control) {
			// not controlled
			osc3Note += 4.0*properties->osc3_freq_sensitive_value;
		}
		else {
			osc3Note += properties->osc3_freq_sensitive_value;
		}
	}
    else if (properties->osc3_freq_sensitivity == OSC3_FREQ_SENSITIVITY_SEMITONES) {
        if (properties->three_kb_control) {
            // not controlled
            osc3Note += 4.0*properties->osc3_freq_semitones_value;
        }
        else {
            osc3Note += properties->osc3_freq_semitones_value;
        }
    }
	else {
		if (properties->three_kb_control) {
			// not controlled
			osc3Note += 4.0*properties->osc3_freq_normal_value;
		}
		else {
			osc3Note += properties->osc3_freq_normal_value;
		}
	}
	// Mod Wheel Bus Destination
	if (properties->mw_destination == MW_DESTINATION_PITCH) {
		double mw_bus = mwPitchPole->tick(INTERNAL_SAMPLE_RATE, mw_bus_tick(), 0.5);
		osc1Note += 36*mw_bus;
		osc2Note += 36*mw_bus;
		osc3Note += 36*mw_bus;
	}
	else if (properties->mw_destination == MW_DESTINATION_OSC_2) {
		double mw_bus = mwPitchPole->tick(INTERNAL_SAMPLE_RATE, mw_bus_tick(), 0.5);
		osc2Note += 36*mw_bus;
	}
	else if (properties->mw_destination == MW_DESTINATION_OSC_3) {
		double mw_bus = mwPitchPole->tick(INTERNAL_SAMPLE_RATE, mw_bus_tick(), 0.5);
		osc3Note += 36*mw_bus;
	}
	// On Bus Destination
	if (properties->on_destination == ON_DESTINATION_PITCH) {
		double on_bus = onPitchPole->tick(INTERNAL_SAMPLE_RATE, on_bus_tick(), 0.5);
		osc1Note += 36*on_bus;
		osc2Note += 36*on_bus;
		osc3Note += 36*on_bus;
	}
	else if (properties->on_destination == ON_DESTINATION_OSC_2) {
		double on_bus = onPitchPole->tick(INTERNAL_SAMPLE_RATE, on_bus_tick(), 0.5);
		osc2Note += 36*on_bus;
	}
	else if (properties->on_destination == ON_DESTINATION_OSC_3) {
		double on_bus = onPitchPole->tick(INTERNAL_SAMPLE_RATE, on_bus_tick(), 0.5);
		osc3Note += 36*on_bus;
	}
	// Random Walk
    osc1Note += 0.002*(properties->drift_amount_value/127.0)*osc1DriftWalk->tick(INTERNAL_SAMPLE_RATE, 3.2f);
    osc2Note += 0.002*(properties->drift_amount_value/127.0)*osc2DriftWalk->tick(INTERNAL_SAMPLE_RATE, 3.0f);
    osc3Note += 0.002*(properties->drift_amount_value/127.0)*osc3DriftWalk->tick(INTERNAL_SAMPLE_RATE, 3.8f);
    osc1Note += 0.002*osc1JitterWalk->tick(INTERNAL_SAMPLE_RATE, 0.95f*200.0f);
    osc2Note += 0.002*osc1JitterWalk->tick(INTERNAL_SAMPLE_RATE, 1.00f*200.0f);
    osc3Note += 0.002*osc1JitterWalk->tick(INTERNAL_SAMPLE_RATE, 1.05f*200.0f);
	osc1Freq = midi_to_freq(osc1Note);
	osc2Freq = midi_to_freq(osc2Note);
	osc3Freq = midi_to_freq(osc3Note);
}

inline void dsp_t::lfo_sync(void) {
	lfo = 0.5;
}

inline void dsp_t::lfo_tick(void) {
	lfoFreq = properties->lfo_rate_normal_value;
	if (properties->lfo_sync == LFO_SYNC_SYNC) {
		lfoFreq = properties->tempo/60/4;
		switch (properties->lfo_rate_synced) {
			case LFO_RATE_SYNCED_16_4 : 
				lfoFreq /= 16.0/4;
				break;
			case LFO_RATE_SYNCED_12_4 :
				lfoFreq /= 12.0/4;
				break;
			case LFO_RATE_SYNCED_8_4 :
				lfoFreq /= 8.0/4;
				break;
			case LFO_RATE_SYNCED_7_4 :
				lfoFreq /= 7.0/4;
				break;
			case LFO_RATE_SYNCED_3_2 :
				lfoFreq /= 3.0/2;
				break;
			case LFO_RATE_SYNCED_5_4 :
				lfoFreq /= 5.0/4;
				break;
			case LFO_RATE_SYNCED_4_4 :
				lfoFreq /= 4.0/4;
				break;
			case LFO_RATE_SYNCED_3_4 :
				lfoFreq /= 3.0/4;
				break;
			case LFO_RATE_SYNCED_1_2 :
				lfoFreq /= 1.0/2;
				break;
			case LFO_RATE_SYNCED_3_8 :
				lfoFreq /= 3.0/8;
				break;
			case LFO_RATE_SYNCED_1_4 :
				lfoFreq /= 1.0/4;
				break;
			case LFO_RATE_SYNCED_3_16 :
				lfoFreq /= 3.0/16;	
				break;
			case LFO_RATE_SYNCED_1_8T :
				lfoFreq /= 1.0/6;	
				break;
			case LFO_RATE_SYNCED_1_8 :
				lfoFreq /= 1.0/8;	
				break;
			case LFO_RATE_SYNCED_1_16T :
				lfoFreq /= 1.0/12;	
				break;
			case LFO_RATE_SYNCED_1_16 :
				lfoFreq /= 1.0/16;	
				break;
			case LFO_RATE_SYNCED_1_32T :
				lfoFreq /= 1.0/24;	
				break;
			case LFO_RATE_SYNCED_1_32 :
				lfoFreq /= 1.0/32;	
				break;
			case LFO_RATE_SYNCED_1_64 :
				lfoFreq /= 1.0/64;	
				break;
			case LFO_RATE_SYNCED_1_128 :
				lfoFreq /= 1.0/128;	
				break;
		}
	}
	if (properties->mw_destination == MW_DESTINATION_PROGRAMMER && properties->mw_pgm_dest == MW_PGM_DEST_LFO_RATE) {
		double mw_bus = mw_bus_tick();
		if (mw_bus > 0) {
			lfoFreq += 4.0*lfoFreq*my_fmin(mw_bus, 1);;
		}
		else {
			lfoFreq += (1.0 - 1.0/4.0)*lfoFreq*my_fmax(mw_bus, -1);
		}
	}
	if (properties->on_destination == ON_DESTINATION_PROGRAMMER && properties->on_pgm_dest == ON_PGM_DEST_LFO_RATE) {
		double on_bus = on_bus_tick();
		if (on_bus > 0) {
			lfoFreq += 4.0*lfoFreq*my_fmin(on_bus, 1);
		}
		else {
			lfoFreq += (1.0 - 1.0/4.0)*lfoFreq*my_fmax(on_bus, -1);
		}
	}
	lfo += lfoFreq/INTERNAL_SAMPLE_RATE;

	if (properties->cv_in_lfo_s_h_trig_connected) {
		if (properties->cv_in_lfo_s_h_trig_value < 0.4) {
			s_h_trig = 0;
		}
		else if (properties->cv_in_lfo_s_h_trig_value > 0.6) {
			if (s_h_trig < 2) {
				s_h_trig++;
			}
		}
		if (s_h_trig == 1) {
			if (properties->cv_in_lfo_s_h_src_connected) {
				lfo_s_h = properties->cv_in_lfo_s_h_src_value;
			}
			else {
				lfo_s_h = noise->tick();
			}
		}
	}
	else if (lfo > 1.0) {
		if (properties->cv_in_lfo_s_h_src_connected) {
			lfo_s_h = properties->cv_in_lfo_s_h_src_value;
		}
		else {
			lfo_s_h = noise->tick();
		}
	}
	lfo_s_h_filt = lfoSHPole->tick(INTERNAL_SAMPLE_RATE, lfo_s_h, 0.99999);

	if (lfo > 1.0) {
		lfo -= 1.0;
	}

	// lfo outputs
	double saw1 = 2.0*lfo - 1.0;
	lfo_square = 1.25*(saw1 < 0) - 0.025;
	lfo_tri = 2.0*my_fabs(saw1) - 1.0;
	// flash led
	int led = (int)(10*(lfo_tri + 1.0)/2.0 + 0.99);
	if (led > 10) {
		led = 10;
	}
	if (lfoFreq < 11.0) {
		outputs->rate_led = led; // 0 looks bad
	}
	else {
		if (properties->lfo_sync == LFO_SYNC_SYNC) {
			outputs->rate_led = (int)(1.5*properties->lfo_rate_synced - 18.5 - 0.01);
		}
		else {
			outputs->rate_led = (int)(20*properties->lfo_rate_normal_filtered - 10 + 0.99);
		}
	}
}

inline double dsp_t::mw_bus_tick(void) {
	if (mwBusTicked) {
		return mwBusOutput;
	}
	// block recursion
	mwBusTicked = true;
	// source
	double source = 0.0;
	switch (properties->mw_source) {
		case MW_SOURCE_TRIANGLE :
			source = lfo_tri;
			break;
		case MW_SOURCE_SQUARE :
			source = my_fmax(0.0, lfo_square);
			break;
		case MW_SOURCE_OSC_3 :
			source = -osc3_tick();
			break;
		case MW_SOURCE_S_H : 
			source = lfo_s_h;
			break;
		//case MW_SOURCE_MOD_1 :
		//	if (properties->cv_in_mod1_connected) {
		//		source = properties->cv_in_mod1_value;
		//	}
		//	else {
		//		source = 0.0;
		//	}
		//	break;
		case MW_SOURCE_PROGRAMMER :
			switch (properties->mw_pgm_source) {
				case MW_PGM_SOURCE_OFF :
					source = 0.0;
					break;
				case MW_PGM_SOURCE_CONSTANT :
					source = 1.535;
					break;
				case MW_PGM_SOURCE_MINUSCONSTANT :
					source = -1.535;
					break;
				case MW_PGM_SOURCE_NOISE :
					source = mwNoisePole->tick(INTERNAL_SAMPLE_RATE, 4.0*noise->tick(), 0.99);
					break;
				case MW_PGM_SOURCE_FILT_ENV :
					source = filt_env_tick();
					break;
				case MW_PGM_SOURCE_MINUSFILT_ENV :
					source = -filt_env_tick();
					break;
				case MW_PGM_SOURCE_S_MINUS_F_ENV :
					source = properties->filter_sustain_filtered - filt_env_tick();
					break;
				case MW_PGM_SOURCE_F_ENV_MINUS_S :
					source = filt_env_tick() - properties->filter_sustain_filtered;
					break;
				case MW_PGM_SOURCE_VOL_ENV :
					source = vol_env_tick();
					break;
				case MW_PGM_SOURCE_MINUSVOL_ENV :
					source = -vol_env_tick();
					break;
				case MW_PGM_SOURCE_S_MINUS_V_ENV :
					source = properties->volume_sustain_filtered - vol_env_tick();
					break;
				case MW_PGM_SOURCE_V_ENV_MINUS_S :
					source = vol_env_tick() - properties->volume_sustain_filtered;
					break;
				case MW_PGM_SOURCE_S_H_FILT :
					source = lfo_s_h_filt;
					break;
				case MW_PGM_SOURCE_OSC_1 :
					source = -osc1_tick();
					break;
				case MW_PGM_SOURCE_OSC_2 :
					source = -osc2_tick();
					break;
			}
			break;
	}
	// shaping
	double shaping = 0.0;
	switch (properties->mw_shaping) {
		case MW_SHAPING_FILTER_ENVELOPE :
			shaping = 0.2 + 3.7*filt_env_tick();
			break;
		case MW_SHAPING_VELOCITY :
			shaping = curNote->velocity/127.0;
			break;
		case MW_SHAPING_PRESSURE :
			shaping = properties->pressure_with_cv;
			break;
		case MW_SHAPING_PROGRAMMER :
			switch (properties->mw_pgm_shaping) {
				case MW_PGM_SHAPING_OFF :
					shaping = 0.0;
					break;
				case MW_PGM_SHAPING_CONSTANT :
					shaping = 1.0;
					break;
				case MW_PGM_SHAPING_PW :
					shaping = 2*(properties->pitch_bend_filtered - 0.5);
					break;
				case MW_PGM_SHAPING_MW :
					shaping = properties->mod_wheel_filtered;
					break;
				case MW_PGM_SHAPING_NOTE :
					shaping = curNote->midiNum/127.0;
					break;
				//case MW_PGM_SHAPING_MOD_1 :
				//	if (properties->cv_in_mod1_connected) {
				//		shaping = properties->cv_in_mod1_value;
				//	}
				//	else {
				//		shaping = 0.0;
				//	}
				//	break;
				//case MW_PGM_SHAPING_MOD_2 :
				//	if (properties->cv_in_mod2_connected) {
				//		shaping = properties->cv_in_mod2_value;
				//	}
				//	else {
				//		shaping = 0.0;
				//	}
				//	break;
				case MW_PGM_SHAPING_LFO_RATE :
					if (properties->lfo_sync == LFO_SYNC_SYNC) {
						shaping = properties->lfo_rate_synced/(double)LFO_RATE_SYNCED_1_128;
					}
					else {
						shaping = properties->lfo_rate_normal_filtered;
					}
					break;
				case MW_PGM_SHAPING_GLIDE :
					shaping = properties->glide_rate;
					break;
				case MW_PGM_SHAPING_MW_AMT :
					shaping = properties->mw_amount_filtered;
					break;
				case MW_PGM_SHAPING_ON_AMT :
					shaping = properties->on_amount_filtered;
					break;
				case MW_PGM_SHAPING_ON_BUS :
					shaping = on_bus_tick();
					break;
				case MW_PGM_SHAPING_1_OCTAVE :
					shaping = properties->osc1_octave/(double)OSC1_OCTAVE_1;
					break;
				case MW_PGM_SHAPING_1_WAVE :
					shaping = properties->osc1_wave_filtered;
					break;
				case MW_PGM_SHAPING_2_FREQ :
					if (properties->osc2_freq_sensitivity) {
						shaping = 2*(properties->osc2_freq_sensitive_filtered- 0.5);
					}
					else {
						shaping = 2*(properties->osc2_freq_normal_filtered- 0.5);
					}
					break;
				case MW_PGM_SHAPING_2_OCTAVE :
					shaping = properties->osc2_octave/(double)OSC2_OCTAVE_1;
					break;
				case MW_PGM_SHAPING_2_WAVE :
					shaping = properties->osc2_wave_filtered;
					break;
				case MW_PGM_SHAPING_3_FREQ :
					if (properties->osc3_freq_sensitivity) {
						shaping = 2*(properties->osc3_freq_sensitive_filtered- 0.5);
					}
					else {
						shaping = 2*(properties->osc3_freq_normal_filtered- 0.5);
					}
					break;
				case MW_PGM_SHAPING_3_OCTAVE :
					shaping = properties->osc3_octave/(double)OSC3_OCTAVE_1;
					break;
				case MW_PGM_SHAPING_3_WAVE :
					shaping = properties->osc3_wave_filtered;
					break;
				//case MW_PGM_SHAPING_EXT_AMT :
				//	shaping = properties->external_mix_filtered;
				//	break;
				case MW_PGM_SHAPING_OSC_1_AMT :
					shaping = properties->osc1_mix_filtered;
					break;
				case MW_PGM_SHAPING_OSC_2_AMT :
					shaping = properties->osc2_mix_filtered;
					break;
				case MW_PGM_SHAPING_OSC_3_AMT :
					shaping = properties->osc3_mix_filtered;
					break;
				case MW_PGM_SHAPING_NOISE_AMT :
					shaping = properties->noise_mix_filtered;
					break;
				case MW_PGM_SHAPING_CUTOFF :
					shaping = properties->cutoff_filtered;
					break;
				case MW_PGM_SHAPING_SPACING :
					shaping = properties->spacing_filtered;
					break;
				case MW_PGM_SHAPING_RESONANCE :
					shaping = properties->resonance_filtered;
					break;
				case MW_PGM_SHAPING_KB_AMT :
					shaping = properties->kb_cont_amount_filtered;
					break;
				case MW_PGM_SHAPING_FILT_ATT :
					shaping = properties->filter_attack_filtered;
					break;
				case MW_PGM_SHAPING_FILT_DEC :
					shaping = properties->filter_decay_filtered;
					break;
				case MW_PGM_SHAPING_FILT_SUS :
					shaping = properties->filter_sustain_filtered;
					break;
				case MW_PGM_SHAPING_FILT_REL :
					shaping = properties->filter_release_filtered;
					break;
				case MW_PGM_SHAPING_VOL_ATT :
					shaping = properties->volume_attack_filtered;
					break;
				case MW_PGM_SHAPING_VOL_DEC :
					shaping = properties->volume_decay_filtered;
					break;
				case MW_PGM_SHAPING_VOL_SUS :
					shaping = properties->volume_sustain_filtered;
					break;
				case MW_PGM_SHAPING_VOL_REL :
					shaping = properties->volume_release_filtered;
					break;
				case MW_PGM_SHAPING_MASTER_VOL :
					shaping = properties->master_volume_filtered;
					break;
			}
	}
	double output = 0.565*source*(1 + 0.89*shaping);
	output *= properties->mw_amount_filtered;
	output *= properties->mod_wheel_filtered;
	mwBusOutput = my_fmin(1.3, output);
	return mwBusOutput;
}

inline double dsp_t::on_bus_tick(void) {
	if (onBusTicked) {
		return onBusOutput;
	}
	// block recursion
	onBusTicked = true;
	// source
	double source = 0.0;
	switch (properties->on_source) {
		case ON_SOURCE_TRIANGLE :
			source = lfo_tri;
			break;
		case ON_SOURCE_SQUARE :
			source = my_fmax(0.0, lfo_square);
			break;
		case ON_SOURCE_OSC_3 :
			source = -osc3_tick();
			break;
		case ON_SOURCE_S_H : 
			source = lfo_s_h;
			break;
		//case ON_SOURCE_MOD_2 :
		//	if (properties->cv_in_mod2_connected) {
		//		source = properties->cv_in_mod2_value;
		//	}
		//	else {
		//		source = 0.0;
		//	}
		//	break;
		case ON_SOURCE_PROGRAMMER :
			switch (properties->on_pgm_source) {
				case ON_PGM_SOURCE_OFF :
					source = 0.0;
					break;
				case ON_PGM_SOURCE_CONSTANT :
					source = 1.535;
					break;
				case ON_PGM_SOURCE_MINUSCONSTANT :
					source = -1.535;
					break;
				case ON_PGM_SOURCE_NOISE :
					source = onNoisePole->tick(INTERNAL_SAMPLE_RATE, 4.0*noise->tick(), 0.99);
					break;
				case ON_PGM_SOURCE_FILT_ENV :
					source = filt_env_tick();
					break;
				case ON_PGM_SOURCE_MINUSFILT_ENV :
					source = -filt_env_tick();
					break;
				case ON_PGM_SOURCE_S_MINUS_F_ENV :
					source = properties->filter_sustain_filtered - filt_env_tick();
					break;
				case ON_PGM_SOURCE_F_ENV_MINUS_S :
					source = filt_env_tick() - properties->filter_sustain_filtered;
					break;
				case ON_PGM_SOURCE_VOL_ENV :
					source = vol_env_tick();
					break;
				case ON_PGM_SOURCE_MINUSVOL_ENV :
					source = -vol_env_tick();
					break;
				case ON_PGM_SOURCE_S_MINUS_V_ENV :
					source = properties->volume_sustain_filtered - vol_env_tick();
					break;
				case ON_PGM_SOURCE_V_ENV_MINUS_S :
					source = vol_env_tick() - properties->volume_sustain_filtered;
					break;
				case ON_PGM_SOURCE_S_H_FILT :
					source = lfo_s_h_filt;
					break;
				case ON_PGM_SOURCE_OSC_1 :
					source = -osc1_tick();
					break;
				case ON_PGM_SOURCE_OSC_2 :
					source = -osc2_tick();
					break;
			}
			break;
	}
	// shaping
	double shaping = 0.0;
	switch (properties->on_shaping) {
		case ON_SHAPING_FILTER_ENVELOPE :
			shaping = 0.2 + 3.7*filt_env_tick();
			break;
		case ON_SHAPING_VELOCITY :
			shaping = curNote->velocity/127.0;
			break;
		case ON_SHAPING_PRESSURE :
			shaping = properties->pressure_with_cv;
			break;
		case ON_SHAPING_PROGRAMMER :
			switch (properties->on_pgm_shaping) {
				case ON_PGM_SHAPING_OFF :
					shaping = 0.0;
					break;
				case ON_PGM_SHAPING_CONSTANT :
					shaping = 1.0;
					break;
				case ON_PGM_SHAPING_PW :
					shaping = 2*(properties->pitch_bend_filtered - 0.5);
					break;
				case ON_PGM_SHAPING_MW :
					shaping = properties->mod_wheel_filtered;
					break;
				case ON_PGM_SHAPING_NOTE :
					shaping = curNote->midiNum/127.0;
					break;
				//case ON_PGM_SHAPING_MOD_1 :
				//	if (properties->cv_in_mod1_connected) {
				//		shaping = properties->cv_in_mod1_value;
				//	}
				//	else {
				//		shaping = 0.0;
				//	}
				//	break;
				//case ON_PGM_SHAPING_MOD_2 :
				//	if (properties->cv_in_mod2_connected) {
				//		shaping = properties->cv_in_mod2_value;
				//	}
				//	else {
				//		shaping = 0.0;
				//	}
				//	break;
				case ON_PGM_SHAPING_LFO_RATE :
					if (properties->lfo_sync == LFO_SYNC_SYNC) {
						shaping = properties->lfo_rate_synced/(double)LFO_RATE_SYNCED_1_128;
					}
					else {
						shaping = properties->lfo_rate_normal_filtered;
					}
					break;
				case ON_PGM_SHAPING_GLIDE :
					shaping = properties->glide_rate;
					break;
				case ON_PGM_SHAPING_MW_AMT :
					shaping = properties->mw_amount_filtered;
					break;
				case ON_PGM_SHAPING_ON_AMT :
					shaping = properties->on_amount_filtered;
					break;
				case ON_PGM_SHAPING_MW_BUS :
					shaping = mw_bus_tick();
					break;
				case ON_PGM_SHAPING_1_OCTAVE :
					shaping = properties->osc1_octave/(double)OSC1_OCTAVE_1;
					break;
				case ON_PGM_SHAPING_1_WAVE :
					shaping = properties->osc1_wave_filtered;
					break;
				case ON_PGM_SHAPING_2_FREQ :
					if (properties->osc2_freq_sensitivity) {
						shaping = 2*(properties->osc2_freq_sensitive_filtered- 0.5);
					}
					else {
						shaping = 2*(properties->osc2_freq_normal_filtered- 0.5);
					}
					break;
				case ON_PGM_SHAPING_2_OCTAVE :
					shaping = properties->osc2_octave/(double)OSC2_OCTAVE_1;
					break;
				case ON_PGM_SHAPING_2_WAVE :
					shaping = properties->osc2_wave_filtered;
					break;
				case ON_PGM_SHAPING_3_FREQ :
					if (properties->osc3_freq_sensitivity) {
						shaping = 2*(properties->osc3_freq_sensitive_filtered- 0.5);
					}
					else {
						shaping = 2*(properties->osc3_freq_normal_filtered- 0.5);
					}
					break;
				case ON_PGM_SHAPING_3_OCTAVE :
					shaping = properties->osc3_octave/(double)OSC3_OCTAVE_1;
					break;
				case ON_PGM_SHAPING_3_WAVE :
					shaping = properties->osc3_wave_filtered;
					break;
				//case ON_PGM_SHAPING_EXT_AMT :
				//	shaping = properties->external_mix_filtered;
				//	break;
				case ON_PGM_SHAPING_OSC_1_AMT :
					shaping = properties->osc1_mix_filtered;
					break;
				case ON_PGM_SHAPING_OSC_2_AMT :
					shaping = properties->osc2_mix_filtered;
					break;
				case ON_PGM_SHAPING_OSC_3_AMT :
					shaping = properties->osc3_mix_filtered;
					break;
				case ON_PGM_SHAPING_NOISE_AMT :
					shaping = properties->noise_mix_filtered;
					break;
				case ON_PGM_SHAPING_CUTOFF :
					shaping = properties->cutoff_filtered;
					break;
				case ON_PGM_SHAPING_SPACING :
					shaping = properties->spacing_filtered;
					break;
				case ON_PGM_SHAPING_RESONANCE :
					shaping = properties->resonance_filtered;
					break;
				case ON_PGM_SHAPING_KB_AMT :
					shaping = properties->kb_cont_amount_filtered;
					break;
				case ON_PGM_SHAPING_FILT_ATT :
					shaping = properties->filter_attack_filtered;
					break;
				case ON_PGM_SHAPING_FILT_DEC :
					shaping = properties->filter_decay_filtered;
					break;
				case ON_PGM_SHAPING_FILT_SUS :
					shaping = properties->filter_sustain_filtered;
					break;
				case ON_PGM_SHAPING_FILT_REL :
					shaping = properties->filter_release_filtered;
					break;
				case ON_PGM_SHAPING_VOL_ATT :
					shaping = properties->volume_attack_filtered;
					break;
				case ON_PGM_SHAPING_VOL_DEC :
					shaping = properties->volume_decay_filtered;
					break;
				case ON_PGM_SHAPING_VOL_SUS :
					shaping = properties->volume_sustain_filtered;
					break;
				case ON_PGM_SHAPING_VOL_REL :
					shaping = properties->volume_release_filtered;
					break;
				case ON_PGM_SHAPING_MASTER_VOL :
					shaping = properties->master_volume_filtered;
					break;
			}
	}
	double output = 0.565*source*(1 + 0.89*shaping);
	output *= properties->on_amount_filtered;
	onBusOutput = my_fmin(1.3, output);
	return onBusOutput;
}

void dsp_t::note(int startIndex, int midiNum, int velocity) {
    //WriteDebug("index: %d, midiNum: %d, velocity: %d\n", startIndex, midiNum, velocity);
    // find an off note
    note_t *iter = curNote;
    do {
        if (!iter->isOn && !iter->isNew && iter != curNote) {
            break;
        }
        iter = iter->next;
    } while (iter != curNote);
    iter->isNew = true;
    iter->isOn = false;
    iter->midiNum = midiNum;
    iter->startIndex = startIndex;
    iter->velocity = velocity;
    if (midiNum == 0) {
        // turn off all notes
        note_t *iter = curNote;
        do {
            iter->isNew = false;
            iter->isOn = false;
            iter->startIndex = 0;
            iter = iter->prev;
        } while (iter != curNote);
    }
}

void dsp_t::note_check(int i) {
    note_t *newNote = curNote;
    note_t *origCurNote = curNote;
    do {
        if (newNote->velocity > 0 && newNote->isNew && i == newNote->startIndex) {
            newNote->isNew = false;
            if (properties->lfo_sync == LFO_SYNC_GATE) {
                if (!curNote->isOn || properties->gate == GATE_RETRIGGER) {
                    lfo_sync();
                }
            }
            if (properties->lfo_sync == LFO_SYNC_KB) {
                lfo_sync();
            }
            if (properties->kb_mode == KB_MODE_LAST) {
                envelopes[ID_ENV1]->update(curNote->isOn);
                envelopes[ID_ENV2]->update(curNote->isOn);
                curNote = newNote;
                curNote->isOn = true;
            }
            else if (properties->kb_mode == KB_MODE_LOWEST) {
                if (!curNote->isOn || newNote->midiNum < curNote->midiNum) {
                    envelopes[ID_ENV1]->update(curNote->isOn);
                    envelopes[ID_ENV2]->update(curNote->isOn);
                    curNote = newNote;
                    curNote->isOn = true;
                }
                else {
                    newNote->isOn = true;
                }
            }
            else if (properties->kb_mode == KB_MODE_HIGHEST) {
                if (!curNote->isOn || newNote->midiNum > curNote->midiNum) {
                    envelopes[ID_ENV1]->update(curNote->isOn);
                    envelopes[ID_ENV2]->update(curNote->isOn);
                    curNote = newNote;
                    curNote->isOn = true;
                }
                else {
                    newNote->isOn = true;
                }
            }
            else if (properties->kb_mode == KB_MODE_SINGLE) {
                bool a_note_on = false;
                note_t *iter = curNote;
                do {
                    if (iter->isOn) {
                        a_note_on = true;
                        break;
                    }
                    iter = iter->prev;
                } while (iter != curNote);
                if (!a_note_on) {
                    envelopes[ID_ENV1]->update(false);
                    envelopes[ID_ENV2]->update(false);
                    curNote = newNote;
                    curNote->isOn = true;
                }
                else {
                    newNote->isOn = true;
                }
            }
        }
        else if (newNote->velocity == 0 && newNote->isNew && i == newNote->startIndex) {
            newNote->isNew = false;
            note_t *iter = curNote;
            do {
                if (iter->midiNum == newNote->midiNum) {
                    iter->isOn = false;
                }
                iter = iter->prev;
            } while (iter != curNote);
            if (properties->kb_mode == KB_MODE_SINGLE) {
                continue;
            }
            bool a_note_on = false;
            iter = curNote;
            note_t *origCurNoteInner = curNote;
            do {
                if (iter->isOn) {
                    if (!a_note_on) {
                        curNote = iter;
                    }
                    a_note_on = true;
                    if (properties->kb_mode == KB_MODE_LAST) {
                        break;
                    }
                    else if (properties->kb_mode == KB_MODE_LOWEST) {
                        if (iter->midiNum < curNote->midiNum) {
                            curNote = iter;
                        }
                    }
                    else if (properties->kb_mode == KB_MODE_HIGHEST) {
                        if (iter->midiNum > curNote->midiNum) {
                            curNote = iter;
                        }
                    }
                }
                iter = iter->prev;
            } while (iter != origCurNoteInner);
            if (curNote != origCurNoteInner) {
                if (a_note_on) {
                    envelopes[ID_ENV1]->update(true);
                    envelopes[ID_ENV2]->update(true);
                }
                else {
                    envelopes[ID_ENV1]->update(false);
                    envelopes[ID_ENV2]->update(false);
                }
            }
        }
        newNote = newNote->next;
    } while (newNote != origCurNote);
}

double dsp_t::pan_tick(void) {
	double new_pan = 0.0;
	bool pan_mod = false;
	if (properties->mw_destination == MW_DESTINATION_PROGRAMMER) {
		if (properties->mw_pgm_dest == MW_PGM_DEST_PAN) {
			new_pan += mw_bus_tick();
			pan_mod = true;
		}
	}
	if (properties->on_destination == ON_DESTINATION_PROGRAMMER) {
		if (properties->on_pgm_dest == ON_PGM_DEST_PAN) {
			new_pan += on_bus_tick();
			pan_mod = true;
		}
	}
    if (properties->cv_in_pan_connected) {
        if (properties->cv_in_pan_value > 0) {
            new_pan += properties->cv_in_pan_value*(1 - new_pan);
        }
        else {
            new_pan += properties->cv_in_pan_value*(1 + new_pan);
        }
		pan_mod = true;
    }
	if (pan_mod || pan_value != 0.0) {
		pan_value = panPole->tick(INTERNAL_SAMPLE_RATE, new_pan, 0.99);
	}
	if (pan_value > 1.0) {
		pan_value = 1.0;
	}
	else if (pan_value < -1.0) {
		pan_value = -1.0;
	}
	return pan_value;
}

void dsp_t::process_mono(int i) {
	note_check(i);
    mwBusTicked = false;
	onBusTicked = false;
    oscWavesTicked = false;
	osc1Ticked = false;
	osc2Ticked = false;
	osc3Ticked = false;
	filtEnvTicked = false;
    volEnvTicked = false;
	filt_env[i] = filt_env_tick();
    vol_env[i] = vol_env_tick();
    gate_prev = properties->gate;
    if (vol_env[i] <= kJBox_SilentThreshold) {
        return;
    }
    lfo_tick();
    update_freqs();
	mixed[i] = 0.333f*mixer_tick();
	pan[i] = pan_tick();
	master_vol[i] = 2.25*master_volume_tick();
}

inline static void note_copy(note_t *dest, const note_t *src) {
	dest->isNew = src->isNew;
	dest->isOn = src->isOn;
	dest->midiNum = src->midiNum;
	dest->startIndex = src->startIndex;
	dest->velocity = src->velocity;
}

// --- Public ---

dsp_t::dsp_t(data_t *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init),
	mwBusTicked(false), mwBusOutput(0.0), onBusTicked(false), onBusOutput(0.0),
	lp_octave_offset_mult(1.0), lp_octave_offset_prev(0.0),
	volEnvOutput(0.0), filtEnvOutput(0.0),
	filtEnvTicked(false), volEnvTicked(false),
	osc1Output(0.0), osc2Output(0.0), osc3Output(0.0),
	oscWavesTicked(false), osc1Ticked(false), osc2Ticked(false), osc3Ticked(false),
	cutoff_value_prev(0.0), cutoff_note_prev(0.0), cutoff_processed_prev(0.0), cutoff_note_opt(0.0),
	lfo(0.0), lfo_tri(0.0), lfo_square(0.0), lfo_s_h(0.0), lfo_s_h_filt(0.0), lfoFreq(50),
	cv_sync(0), s_h_trig(0), prev_cv_midi_num(0), prev_cv_velocity(0),
	prev_cv_in_gate_connected(false), midiNumGlide(60),
	external_sample(0.0), pan_value(0.0) {
    
    my_counter = 0;
    wavetables = new wavetables_t(properties_init, outputs_init);
    oscillators = new oscillators_t(properties_init, outputs_init, wavetables, 0);
    oscWaves = zeros;
        
    for (int i = 0; i < 2; i++) {
        envelopes[i] = new envelope_t(properties_init, i);
    }

	// notes, doubly linked list
	for (int i = 0; i < NUM_NOTES-1; i++) {
		notes[i].isNew = false;
		notes[i].isOn = false;
		notes[i].midiNum = 60;
		notes[i].velocity = 0;
		notes[i].next = notes+i+1;
		notes[i+1].prev = notes+i;
	}
	notes[NUM_NOTES-1].isNew = false;
	notes[NUM_NOTES-1].isOn = false;
	notes[NUM_NOTES-1].midiNum = 60;
	notes[NUM_NOTES-1].velocity = 0;
	notes[NUM_NOTES-1].next = notes;
	notes[0].prev = notes+NUM_NOTES-1;
	curNote = notes;
	// External
	external_leaky = new leaky_t();
	// OSC 1
    osc1JitterWalk = new jitter_walk_t(-2);
	osc1DriftWalk = new smooth_random_walk_t(-2);
	osc1Freq = properties->master_tune_value;
	// OSC 2
    osc2JitterWalk = new jitter_walk_t(0);
	osc2DriftWalk = new smooth_random_walk_t(0);
	osc2Freq = properties->master_tune_value;
	// OSC 3
    osc3JitterWalk = new jitter_walk_t(2);
	osc3DriftWalk = new smooth_random_walk_t(2);
	osc3Freq = properties->master_tune_value;
	// Noise
	noise = new noise_t();
	classicFilter = new tf1s_t();
	noiseDCBlocker = new dcblocker_t();
	pinkFilter = new pink_filter_t();
	// Mod Busses
	mwPitchPole = new pole_t(0.0);
	onPitchPole = new pole_t(0.0);
	mwNoisePole = new pole_t(0.0);
	onNoisePole = new pole_t(0.0);
	// LFO
	lfoSHPole = new pole_t(0.0);
	// Filters
	for (int i = 0; i < number_of_channels; i++) {
		vcf_lp[i] = new vcf_lp_t();
		vcf_hp[i] = new vcf_hp_t();
		resonator[i] = new resonator_t();
	}
	cutoffNotePole = new pole_t(60);
	spacingPole = new pole_t;
	// Pan
	panPole = new pole_t;
	// Master Volume
	volPole = new pole_t;
    
    internalRateBuffer = new circular_buffer_simd_t();
    outputBuffer = new circular_buffer_simd_t();
    outputResampler = new resample_simd_t();
    buffering_count = 0;
        
    gate_prev = GATE_LEGATO;
}

dsp_t::~dsp_t() {
    delete wavetables;
    delete oscillators;
    for (int i = 0; i < 2; i++) {
        delete envelopes[i];
    }
    delete external_leaky;
    // OSC 1
    delete osc1JitterWalk;
    delete osc1DriftWalk;
    // OSC 2
    delete osc2JitterWalk;
    delete osc2DriftWalk ;
    // OSC 3
    delete osc3JitterWalk;
    delete osc3DriftWalk;
    // Noise
    delete noise;
    delete classicFilter;
    delete noiseDCBlocker ;
    delete pinkFilter;
    // Mod Busses
    delete mwPitchPole;
    delete onPitchPole;
    delete mwNoisePole;
    delete onNoisePole;
    // LFO
    delete lfoSHPole;
    // Filters
    for (int i = 0; i < number_of_channels; i++) {
        delete vcf_lp[i];
        delete vcf_hp[i];
        delete resonator[i];
    }
    delete cutoffNotePole;
    delete spacingPole;
    // Pan
    delete panPole;
    // Master Volume
    delete volPole;
    
    delete internalRateBuffer;
    delete outputBuffer;
    delete outputResampler;
}

void dsp_t::reset(void) {
	// shut off the notes
	note_t off;
	off.isNew = false;
	off.isOn = false;
	off.midiNum = 60;
	off.startIndex = 0;
	off.velocity = 0;
	for (int i = 0; i < NUM_NOTES; i++) {
		note_copy(notes+i, &off);
	}
	midiNumGlide = 60;
}

void dsp_t::init(const dsp_t *const prev) {
	// danger, never copy a pointer
	// copy the notes
	for (int i = 0; i < NUM_NOTES; i++) {
		note_copy(notes+i, prev->notes+i);
		if (prev->curNote == prev->notes+i) {
			curNote = notes+i;
		}
	}
	// filters
	for (int i = 0; i < number_of_channels; i++) {
		vcf_lp[i]->reset();
		vcf_hp[i]->reset();
	}
    cutoff_value_prev = -1.0;
    cutoff_processed_prev = -1.0;
    cutoff_note_prev = -1.0;
    lp_octave_offset_prev = -1.0;
	// oscillators
	midiNumGlide = prev->midiNumGlide;
	osc1DriftWalk->set(prev->osc1DriftWalk->get());
	osc2DriftWalk->set(prev->osc2DriftWalk->get());
	osc3DriftWalk->set(prev->osc3DriftWalk->get());
	// lfo
	lfo = prev->lfo;
    // envelopes
    for (int i = 0; i < 2; i++) {
        envelopes[i]->copy(prev->envelopes[i]);
    }
}

void dsp_t::transport(float beats) {
	if (properties->lfo_sync == LFO_SYNC_SYNC) {
		double time = 60*beats/properties->tempo;
		double period = 1.0/lfoFreq;
		double sync = fmod(time, period);
        lfo = sync/period;
	}
}	

void dsp_t::process(TJBox_AudioSample **out_samples, int buf_size, int total_frame_count) {
	// gate and note cv
	int cv_midi_num = 0;
	if (properties->cv_in_note_connected) {
		cv_midi_num = (int)(properties->cv_in_note_value*127 + 0.5);
		if (cv_midi_num < 0) {
			cv_midi_num = 1;
		}
	}
	int cv_velocity = 0;
	if (properties->cv_in_gate_connected) {
		cv_velocity = (int)(properties->cv_in_gate_value*127 + 0.5);
		prev_cv_in_gate_connected = true;
    }
	else if (prev_cv_in_gate_connected) {
		cv_velocity = 0;
		prev_cv_in_gate_connected = false;
	}
	if ((cv_midi_num != prev_cv_midi_num && cv_midi_num != 0) || cv_velocity != prev_cv_velocity) {
		note(0, prev_cv_midi_num, 0);
		note(0, cv_midi_num, cv_velocity);
		prev_cv_midi_num = cv_midi_num;
		prev_cv_velocity = cv_velocity;
	}
	// lfo sync cv
	if (properties->cv_in_lfo_sync_connected) {
		if (properties->cv_in_lfo_sync_value < 0.4) {
			cv_sync = 0;
		}
		else if (properties->cv_in_lfo_sync_value > 0.6) {
			if (cv_sync < 2) {
				cv_sync++;
			}
		}
		if (cv_sync == 1) {
			//WriteDebug("LFO sync\n");
			lfo_sync();
		}
	}
	// audio processing
    //if (total_frame_count <= 32 && buffering_count >= 32) {
    //    buffering_count -= 32;
    //}
    //else if (buffering_count < 8*32) {
    //    buffering_count += 8;
    //}
    int i = 0;
    double rho = (double)properties->system_sample_rate/INTERNAL_SAMPLE_RATE;
    while (outputBuffer->offset() < buf_size + buffering_count || i == 0) {
        if (my_counter % USE_COUNTERS_DIVIDER == 0) {
            wavetables->decrement_use_counters();
            my_counter = 0;
        }
        my_counter++;
		properties->tick(4);
        float4x32 out_sample = zeros;
        if (properties->audio_out_left_connected) {
			if (properties->audio_in_external_connected) {
                external_sample = 0.0; //in_samples[left_channel][i];
				double level = external_leaky->tick(INTERNAL_SAMPLE_RATE, 0.1, external_sample);
				int external_led = (int)(level*800);
				if (external_led > 9) {
					external_led = 9;
				}
				outputs->external_led = external_led;
			}
			else {
				external_sample = 0.0;
			}
			process_mono(i);
            if (vol_env[i] > kJBox_SilentThreshold) {
                // Left channel
                if (properties->audio_out_right_connected) {
                    if (vol_env[i] > kJBox_SilentThreshold) {
                        out_sample[left_channel] = (float)((1.0 - pan[i])*vol_env[i]*master_vol[i]*filter_tick(mixed[i], filt_env[i], left_channel, false));
                    }
                    else {
                        out_sample[left_channel] = 0.0;
                    }
                }
                else {
                    if (vol_env[i] > kJBox_SilentThreshold) {
                        out_sample[left_channel] = (float)(master_vol[i]*vol_env[i]*filter_tick(mixed[i], filt_env[i], left_channel, true));
                    }
                    else {
                        out_sample[left_channel] = 0.0;
                    }
                }
                // Right channel
                if (vol_env[i] > kJBox_SilentThreshold) {
                    out_sample[right_channel] = (float)((1.0 + pan[i])*master_vol[i]*vol_env[i]*filter_tick(mixed[i], filt_env[i], right_channel, false));
                }
                else {
                    out_sample[right_channel] = 0.0;
                }
            }
		}
		else if (properties->audio_out_right_connected) {
			process_mono(i);
            if (vol_env[i] > kJBox_SilentThreshold) {
                // Left channel
                out_sample[left_channel] = 0.0;
                // Right channel
                if (vol_env[i] > kJBox_SilentThreshold) {
                    out_sample[right_channel] = (float)(master_vol[i]*vol_env[i]*filter_tick(mixed[i], filt_env[i], right_channel, true));
                }
                else {
                    out_sample[right_channel] = 0.0;
                }
            }
		}
		else {
			out_sample[left_channel] = 0.0;
			out_sample[right_channel] = 0.0;
		}
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            internalRateBuffer->pushSample(out_sample);
            outputResampler->ccrma(internalRateBuffer, outputBuffer, rho, true);
        }
        else {
            outputBuffer->pushSample(out_sample);
        }
        i++;
	}
    for (; i < buf_size; i++) {
        note_check(i);
    }
    for (int i = 0; i < buf_size; i++) {
        float4x32 out_sample = outputBuffer->popSample();
        out_samples[left_channel][i] = out_sample[left_channel];
        out_samples[right_channel][i] = out_sample[right_channel];
    }
	// gate led
	if (curNote->isOn || properties->gate == GATE_ON) {
		outputs->gate_led = 10;
		outputs->cv_out_gate = (float)(curNote->velocity/127.0);
	}
	else {
		outputs->gate_led = 0;
		outputs->cv_out_gate = (float)0.0;
	}
	// cv outputs
	outputs->cv_out_note = (float)(curNote->midiNum/127.0);
	outputs->cv_out_pitch = (float)(2*properties->pitch_bend_filtered - 1.0);
	outputs->cv_out_mw = (float)(properties->mod_wheel_filtered);
	outputs->cv_out_pressure = (float)(properties->pressure_with_cv);
	outputs->cv_out_sustain = (float)(properties->sustain_with_cv);
	outputs->cv_out_mw_bus = (float)mw_bus_tick();
	outputs->cv_out_on_bus = (float)on_bus_tick();
	outputs->cv_out_tri = (float)lfo_tri;
	outputs->cv_out_square = (float)lfo_square;
	outputs->cv_out_s_h = (float)lfo_s_h;
	outputs->cv_out_s_h_filt = (float)lfo_s_h_filt;
	outputs->cv_out_filt_env = (float)filt_env_tick();
	outputs->cv_out_vol_env = (float)vol_env_tick();
}
