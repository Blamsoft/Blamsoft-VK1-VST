-- Viking Main
-- Copyright 2017 Blamsoft, Inc.
format_version = "1.0"

rtc_bindings = {
}

global_rtc = {
}

sample_rate_setup = {
	native = {
		22050,
		44100,
		48000,
		88200,
		96000,
		192000
	}
}

rt_input_setup = {
	notify = {
		"/environment/*",
		"/note_states/*",
		"/transport/play_pos",
		"/transport/tempo",
		"/transport/request_reset_audio",
		"/custom_properties/*",
        "/audio_inputs/audio_in_external/*",
        "/audio_outputs/audio_out_left/*",
        "/audio_outputs/audio_out_right/*",
        "/cv_inputs/cv_in_gate/*",
        "/cv_inputs/cv_in_note/*",
        "/cv_inputs/cv_in_pitch/*",
        "/cv_inputs/cv_in_mw/*",
        "/cv_inputs/cv_in_pressure/*",
        "/cv_inputs/cv_in_mod1/*",
        "/cv_inputs/cv_in_mod2/*",
        "/cv_inputs/cv_in_cutoff/*",
        "/cv_inputs/cv_in_resonance/*",
        "/cv_inputs/cv_in_lfo_rate/*",
        "/cv_inputs/cv_in_lfo_sync/*",
        "/cv_inputs/cv_in_lfo_s_h_src/*",
        "/cv_inputs/cv_in_lfo_s_h_trig/*",
        "/cv_inputs/cv_in_osc1_wave/*",
        "/cv_inputs/cv_in_osc2_wave/*",
        "/cv_inputs/cv_in_osc3_wave/*",
        "/cv_inputs/cv_in_rel_on/*",
        "/cv_inputs/cv_in_env_rate/*",
        "/cv_inputs/cv_in_pan/*",
        "/cv_inputs/cv_in_vol/*",
        "/cv_inputs/cv_in_sustain/*",
        "/cv_outputs/cv_out_gate/*",
        "/cv_outputs/cv_out_note/*",
        "/cv_outputs/cv_out_pitch/*",
        "/cv_outputs/cv_out_mw/*",
        "/cv_outputs/cv_out_pressure/*",
        "/cv_outputs/cv_out_mw_bus/*",
        "/cv_outputs/cv_out_on_bus/*",
        "/cv_outputs/cv_out_tri/*",
        "/cv_outputs/cv_out_square/*",
        "/cv_outputs/cv_out_s_h/*",
        "/cv_outputs/cv_out_s_h_filt/*",
        "/cv_outputs/cv_out_filt_env/*",
        "/cv_outputs/cv_out_vol_env/*",
        "/cv_outputs/cv_out_sustain/*",
	}
}


