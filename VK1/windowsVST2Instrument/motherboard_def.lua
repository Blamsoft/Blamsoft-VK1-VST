-- Viking Properties Script
-- Copyright 2017 Blamsoft, Inc.
format_version = "1.0"

custom_properties = jbox.property_set{
    document_owner = {
        properties = {
            pitch_range = jbox.number{
                property_tag = 200,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Pitch Bend Range"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                    jbox.ui_text("3"),
                    jbox.ui_text("4"),
                    jbox.ui_text("5"),
                    jbox.ui_text("6"),
                    jbox.ui_text("7"),
                    jbox.ui_text("8"),
                    jbox.ui_text("9"),
                    jbox.ui_text("10"),
                    jbox.ui_text("11"),
                    jbox.ui_text("12"),
                    jbox.ui_text("13"),
                    jbox.ui_text("14"),
                    jbox.ui_text("15"),
                    jbox.ui_text("16"),
                    jbox.ui_text("17"),
                    jbox.ui_text("18"),
                    jbox.ui_text("19"),
                    jbox.ui_text("20"),
                    jbox.ui_text("21"),
                    jbox.ui_text("22"),
                    jbox.ui_text("23"),
                    jbox.ui_text("24"),
                },
            },
            pitch_bend = jbox.number{
                property_tag = 201,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Pitch Bend"),
            },
            mod_wheel = jbox.number{
                property_tag = 202,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Mod Wheel"),
            },
            pressure = jbox.performance_aftertouch{
                property_tag = 203,
            },
            sustain = jbox.performance_sustainpedal{
                property_tag = 204,
            },
            lfo_rate_normal = jbox.number{
                property_tag = 205,
                default = 0.25,
                ui_name = jbox.ui_text("LFO Rate"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 0.2*math.pow(2, 7.9657842846620870436109582884682*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (1/7.9657842846620870436109582884682)*math.log10(gui_value/0.2)/math.log10(2);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=1}
                    },
                })
            },
            lfo_rate_synced = jbox.number{
                property_tag = 206,
                default = 6,
                steps = 20,
                ui_name = jbox.ui_text("LFO Rate Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            lfo_sync = jbox.number{
                property_tag = 207,
                default = 0,
                steps = 4,
                ui_name = jbox.ui_text("LFO Sync"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Free"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("KB"),
                    jbox.ui_text("Sync"),
                },
            },
            fine_tune = jbox.number{
                property_tag = 208,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -3,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
                ui_name = jbox.ui_text("Fine Tune"),
            },
            glide_rate = jbox.number{
                property_tag = 209,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Glide Rate"),
            },
            mw_source = jbox.number{
                property_tag = 210,
                default = 0,
                steps = 5,
                ui_name = jbox.ui_text("Mod Wheel Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Triangle"),
                    jbox.ui_text("Square"),
                    jbox.ui_text("OSC 3"),
                    jbox.ui_text("S+H"),
                    jbox.ui_text("Programmer"),
                },
            },
            mw_destination = jbox.number{
                property_tag = 211,
                default = 0,
                steps = 6,
                ui_name = jbox.ui_text("Mod Wheel Destination"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pitch"),
                    jbox.ui_text("OSC 2"),
                    jbox.ui_text("OSC 3"),
                    jbox.ui_text("Filter"),
                    jbox.ui_text("Wave"),
                    jbox.ui_text("Programmer"),
                },
            },
            mw_shaping = jbox.number{
                property_tag = 212,
                default = 3,
                steps = 4,
                ui_name = jbox.ui_text("Mod Wheel Shaping"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Filter Envelope"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Pressure"),
                    jbox.ui_text("Programmer"),
                },
            },
            mw_amount = jbox.number{
                property_tag = 213,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Mod Wheel Amount"),
            },
            on_source = jbox.number{
                property_tag = 214,
                default = 0,
                steps = 5,
                ui_name = jbox.ui_text("On Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Triangle"),
                    jbox.ui_text("Square"),
                    jbox.ui_text("OSC 3"),
                    jbox.ui_text("S+H"),
                    jbox.ui_text("Programmer"),
                },
            },
            on_destination = jbox.number{
                property_tag = 215,
                default = 0,
                steps = 6,
                ui_name = jbox.ui_text("On Destination"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pitch"),
                    jbox.ui_text("OSC 2"),
                    jbox.ui_text("OSC 3"),
                    jbox.ui_text("Filter"),
                    jbox.ui_text("Wave"),
                    jbox.ui_text("Programmer"),
                },
            },
            on_shaping = jbox.number{
                property_tag = 216,
                default = 3,
                steps = 4,
                ui_name = jbox.ui_text("On Shaping"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Filter Envelope"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Pressure"),
                    jbox.ui_text("Programmer"),
                },
            },
            on_amount = jbox.number{
                property_tag = 217,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("On Amount"),
            },
            osc1_octave = jbox.number{
                property_tag = 218,
                default = 2,
                steps = 6,
                ui_name = jbox.ui_text("Osc 1 Octave"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("32'"),
                    jbox.ui_text("16'"),
                    jbox.ui_text("8'"),
                    jbox.ui_text("4'"),
                    jbox.ui_text("2'"),
                    jbox.ui_text("1'"),
                },
            },
            osc1_wave = jbox.number{
                property_tag = 219,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 1 Wave"),
            },
            one_two_sync = jbox.number{
                property_tag = 220,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Osc 1 - Osc 2 Sync"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc2_freq_normal = jbox.number{
                property_tag = 221,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -7,
                    max = 7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 2 Frequency"),
            },
            osc2_freq_sensitive = jbox.number{
                property_tag = 222,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -0.7,
                    max = 0.7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=2},
                    },
                },
                ui_name = jbox.ui_text("Osc 2 Frequency Fine"),
            },
            osc2_freq_semitones = jbox.number{
                property_tag = 223,
                default = 0,
                steps = 15,
                ui_type = jbox.ui_linear{
                    min = -7,
                    max = 7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=0},
                    },
                },
                ui_name = jbox.ui_text("Osc 2 Frequency Semi"),
            },
            osc2_octave = jbox.number{
                property_tag = 224,
                default = 2,
                steps = 6,
                ui_name = jbox.ui_text("Osc 2 Octave"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("32'"),
                    jbox.ui_text("16'"),
                    jbox.ui_text("8'"),
                    jbox.ui_text("4'"),
                    jbox.ui_text("2'"),
                    jbox.ui_text("1'"),
                },
            },
            osc2_wave = jbox.number{
                property_tag = 225,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 2 Wave"),
            },
            osc3_freq_normal = jbox.number{
                property_tag = 226,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -7,
                    max = 7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 3 Frequency"),
            },
            osc3_freq_sensitive = jbox.number{
                property_tag = 227,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -0.7,
                    max = 0.7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=2},
                    },
                },
                ui_name = jbox.ui_text("Osc 3 Frequency Fine"),
            },
            osc3_freq_semitones = jbox.number{
                property_tag = 228,
                default = 0,
                steps = 15,
                ui_type = jbox.ui_linear{
                    min = -7,
                    max = 7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=0},
                    },
                },
                ui_name = jbox.ui_text("Osc 3 Frequency Semi"),
            },
            osc3_octave = jbox.number{
                property_tag = 229,
                default = 2,
                steps = 6,
                ui_name = jbox.ui_text("Osc 3 Octave"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("32'"),
                    jbox.ui_text("16'"),
                    jbox.ui_text("8'"),
                    jbox.ui_text("4'"),
                    jbox.ui_text("2'"),
                    jbox.ui_text("1'"),
                },
            },
            osc3_wave = jbox.number{
                property_tag = 230,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 3 Wave"),
            },
            three_one_fm = jbox.number{
                property_tag = 231,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Osc 3 - Osc 1 FM"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            three_kb_control = jbox.number{
                property_tag = 232,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Osc 3 KB Control"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("On"),
                    jbox.ui_text("Off"),
                },
            },
            three_frequency = jbox.number{
                property_tag = 233,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Osc 3 Frequency Range"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Hi"),
                    jbox.ui_text("Lo"),
                },
            },
            osc1_mix = jbox.number{
                property_tag = 234,
                default = 0.75,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 1 Volume"),
            },
            osc1_on = jbox.number{
                property_tag = 235,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Osc 1 On"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc2_mix = jbox.number{
                property_tag = 236,
                default = 0.75,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 2 Volume"),
            },
            osc2_on = jbox.number{
                property_tag = 237,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Osc 2 On"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc3_mix = jbox.number{
                property_tag = 238,
                default = 0.75,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Osc 3 Volume"),
            },
            osc3_on = jbox.number{
                property_tag = 239,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Osc 3 On"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            noise_mix = jbox.number{
                property_tag = 240,
                default = 0.75,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Noise Volume"),
            },
            noise_on = jbox.number{
                property_tag = 241,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Noise On"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            cutoff = jbox.number{
                property_tag = 242,
                default = 0.75,
                ui_name = jbox.ui_text("Cutoff"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 20*math.pow(2, 9.2288186904958808771943778029266*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return math.log10(gui_value/20)/math.log10(2)/9.2288186904958808771943778029266;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=0}
                    },
                })
            },
            spacing = jbox.number{
                property_tag = 243,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -3,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Spacing"),
            },
            resonance = jbox.number{
                property_tag = 244,
                default = 0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Resonance"),
            },
            resonance_compensation = jbox.number{
                property_tag = 245,
                default = 0.25,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Resonance Compensation"),
            },
            kb_cont_amount = jbox.number{
                property_tag = 246,
                default = 1.0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Keyboard Control Amount"),
            },
            mode = jbox.number{
                property_tag = 247,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Filter Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Dual LP"),
                    jbox.ui_text("HP/LP"),
                },
            },
            filter_attack = jbox.number{
                property_tag = 248,
                default = 0,
                ui_name = jbox.ui_text("Filter Attack"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.25*(math.log10(gui_value) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            filter_decay = jbox.number{
                property_tag = 249,
                default = 0,
                ui_name = jbox.ui_text("Filter Decay"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.25*(math.log10(gui_value) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            filter_sustain = jbox.number{
                property_tag = 250,
                default = 1.0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Filter Sustain"),
            },
            filter_release = jbox.number{
                property_tag = 251,
                default = 0,
                ui_name = jbox.ui_text("Filter Release"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.25*(math.log10(gui_value) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            filter_amount = jbox.number{
                property_tag = 252,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = -5,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Amount to Filter"),
            },
            volume_attack = jbox.number{
                property_tag = 253,
                default = 0,
                ui_name = jbox.ui_text("Volume Attack"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.25*(math.log10(gui_value) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            volume_decay = jbox.number{
                property_tag = 254,
                default = 0,
                ui_name = jbox.ui_text("Volume Decay"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.25*(math.log10(gui_value) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            volume_sustain = jbox.number{
                property_tag = 255,
                default = 1.0,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Volume Sustain"),
            },
            volume_release = jbox.number{
                property_tag = 256,
                default = 0,
                ui_name = jbox.ui_text("Volume Release"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.25*(math.log10(gui_value) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            master_volume = jbox.number{
                property_tag = 257,
                default = 0.75,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
                ui_name = jbox.ui_text("Master Volume"),
            },
            mw_pgm_source = jbox.number{
                property_tag = 258,
                default = 3,
                steps = 15,
                ui_name = jbox.ui_text("MW PGM Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Constant"),
                    jbox.ui_text("-Constant"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("Filt Env"),
                    jbox.ui_text("-Filt Env"),
                    jbox.ui_text("S - F. Env"),
                    jbox.ui_text("F. Env - S"),
                    jbox.ui_text("Vol Env"),
                    jbox.ui_text("-Vol Env"),
                    jbox.ui_text("S - V. Env"),
                    jbox.ui_text("V. Env - S"),
                    jbox.ui_text("S+H Filt"),
                    jbox.ui_text("Osc 1"),
                    jbox.ui_text("Osc 2"),
                },
            },
            mw_pgm_dest = jbox.number{
                property_tag = 259,
                default = 0,
                steps = 9,
                ui_name = jbox.ui_text("MW PGM Destination"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("LFO Rate"),
                    jbox.ui_text("Resonance"),
                    jbox.ui_text("Spacing"),
                    jbox.ui_text("Pan"),
                    jbox.ui_text("Osc 1 Amt"),
                    jbox.ui_text("Osc 2 Amt"),
                    jbox.ui_text("Osc 3 Amt"),
                    jbox.ui_text("Noise Amt"),
                    jbox.ui_text("Master Vol"),
                },
            },
            mw_pgm_shaping = jbox.number{
                property_tag = 260,
                default = 1,
                steps = 36,
                ui_name = jbox.ui_text("MW PGM Shaping"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Constant"),
                    jbox.ui_text("PW"),
                    jbox.ui_text("MW"),
                    jbox.ui_text("Note"),
                    jbox.ui_text("LFO Rate"),
                    jbox.ui_text("Glide"),
                    jbox.ui_text("MW Amt"),
                    jbox.ui_text("On Amt"),
                    jbox.ui_text("On Bus"),
                    jbox.ui_text("1 Octave"),
                    jbox.ui_text("1 Wave"),
                    jbox.ui_text("2 Freq"),
                    jbox.ui_text("2 Octave"),
                    jbox.ui_text("2 Wave"),
                    jbox.ui_text("3 Freq"),
                    jbox.ui_text("3 Octave"),
                    jbox.ui_text("3 Wave"),
                    jbox.ui_text("Osc 1 Amt"),
                    jbox.ui_text("Osc 2 Amt"),
                    jbox.ui_text("Osc 3 Amt"),
                    jbox.ui_text("Noise Amt"),
                    jbox.ui_text("Cutoff"),
                    jbox.ui_text("Spacing"),
                    jbox.ui_text("Resonance"),
                    jbox.ui_text("KB Amt"),
                    jbox.ui_text("Filt Att"),
                    jbox.ui_text("Filt Dec"),
                    jbox.ui_text("Filt Sus"),
                    jbox.ui_text("Filt Rel"),
                    jbox.ui_text("Filt Amt"),
                    jbox.ui_text("Vol Att"),
                    jbox.ui_text("Vol Dec"),
                    jbox.ui_text("Vol Sus"),
                    jbox.ui_text("Vol Rel"),
                    jbox.ui_text("Master Vol"),
                },
            },
            on_pgm_source = jbox.number{
                property_tag = 261,
                default = 3,
                steps = 15,
                ui_name = jbox.ui_text("On PGM Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Constant"),
                    jbox.ui_text("-Constant"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("Filt Env"),
                    jbox.ui_text("-Filt Env"),
                    jbox.ui_text("S - F. Env"),
                    jbox.ui_text("F. Env - S"),
                    jbox.ui_text("Vol Env"),
                    jbox.ui_text("-Vol Env"),
                    jbox.ui_text("S - V. Env"),
                    jbox.ui_text("V. Env - S"),
                    jbox.ui_text("S+H Filt"),
                    jbox.ui_text("Osc 1"),
                    jbox.ui_text("Osc 2"),
                },
            },
            on_pgm_dest = jbox.number{
                property_tag = 262,
                default = 0,
                steps = 9,
                ui_name = jbox.ui_text("On PGM Destination"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("LFO Rate"),
                    jbox.ui_text("Resonance"),
                    jbox.ui_text("Spacing"),
                    jbox.ui_text("Pan"),
                    jbox.ui_text("Osc 1 Amt"),
                    jbox.ui_text("Osc 2 Amt"),
                    jbox.ui_text("Osc 3 Amt"),
                    jbox.ui_text("Noise Amt"),
                    jbox.ui_text("Master Vol"),
                },
            },
            on_pgm_shaping = jbox.number{
                property_tag = 263,
                default = 1,
                steps = 36,
                ui_name = jbox.ui_text("On PGM Shaping"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Constant"),
                    jbox.ui_text("PW"),
                    jbox.ui_text("MW"),
                    jbox.ui_text("Note"),
                    jbox.ui_text("LFO Rate"),
                    jbox.ui_text("Glide"),
                    jbox.ui_text("MW Amt"),
                    jbox.ui_text("MW Bus"),
                    jbox.ui_text("On Amt"),
                    jbox.ui_text("1 Octave"),
                    jbox.ui_text("1 Wave"),
                    jbox.ui_text("2 Freq"),
                    jbox.ui_text("2 Octave"),
                    jbox.ui_text("2 Wave"),
                    jbox.ui_text("3 Freq"),
                    jbox.ui_text("3 Octave"),
                    jbox.ui_text("3 Wave"),
                    jbox.ui_text("Osc 1 Amt"),
                    jbox.ui_text("Osc 2 Amt"),
                    jbox.ui_text("Osc 3 Amt"),
                    jbox.ui_text("Noise Amt"),
                    jbox.ui_text("Cutoff"),
                    jbox.ui_text("Spacing"),
                    jbox.ui_text("Resonance"),
                    jbox.ui_text("KB Amt"),
                    jbox.ui_text("Filt Att"),
                    jbox.ui_text("Filt Dec"),
                    jbox.ui_text("Filt Sus"),
                    jbox.ui_text("Filt Rel"),
                    jbox.ui_text("Filt Amt"),
                    jbox.ui_text("Vol Att"),
                    jbox.ui_text("Vol Dec"),
                    jbox.ui_text("Vol Sus"),
                    jbox.ui_text("Vol Rel"),
                    jbox.ui_text("Master Vol"),
                },
            },
            lp_poles = jbox.number{
                property_tag = 264,
                default = 3,
                steps = 4,
                ui_name = jbox.ui_text("Low Pass Poles"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                    jbox.ui_text("3"),
                    jbox.ui_text("4"),
                },
            },
            hp_poles = jbox.number{
                property_tag = 265,
                default = 0,
                steps = 4,
                ui_name = jbox.ui_text("High Pass Poles"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                    jbox.ui_text("3"),
                    jbox.ui_text("4"),
                },
            },
            filter_circuit = jbox.number{
                property_tag = 266,
                default = 0,
                steps = 6,
                ui_name = jbox.ui_text("Filter Circuit"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Standard"),
                    jbox.ui_text("HQ"),
                    jbox.ui_text("Bypass"),
                    jbox.ui_text("Drive I"),
                    jbox.ui_text("Drive II"),
                    jbox.ui_text("Drive III"),
                },
            },
            noise_circuit = jbox.number{
                property_tag = 267,
                default = 0,
                steps = 3,
                ui_name = jbox.ui_text("Noise Circuit"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Classic"),
                    jbox.ui_text("White"),
                    jbox.ui_text("Pink"),
                },
            },
            gate = jbox.number{
                property_tag = 268,
                default = 0,
                steps = 3,
                ui_name = jbox.ui_text("Gate Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Legato"),
                    jbox.ui_text("On"),
                    jbox.ui_text("Retrigger"),
                },
            },
            kb_mode = jbox.number{
                property_tag = 269,
                default = 0,
                steps = 4,
                ui_name = jbox.ui_text("Keyboard Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Last"),
                    jbox.ui_text("Lowest"),
                    jbox.ui_text("Highest"),
                    jbox.ui_text("Single"),
                },
            },
            osc2_freq_sensitivity = jbox.number{
                property_tag = 270,
                default = 0,
                steps = 3,
                ui_name = jbox.ui_text("Osc 2 Frequency Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Normal"),
                    jbox.ui_text("Fine"),
                    jbox.ui_text("Semitones"),
                },
            },
            osc3_freq_sensitivity = jbox.number{
                property_tag = 271,
                default = 0,
                steps = 3,
                ui_name = jbox.ui_text("Osc 3 Frequency Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Normal"),
                    jbox.ui_text("Fine"),
                    jbox.ui_text("Semitones"),
                },
            },
            glide_on = jbox.boolean{
                property_tag = 272,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Glide On"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            release_on = jbox.boolean{
                property_tag = 273,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Release On"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc1_stretch = jbox.number{
                property_tag = 274,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = 0.98,
                    max = 1.02,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=4},
                    },
                },
                ui_name = jbox.ui_text("Osc 1 Stretch"),
            },
            osc2_stretch = jbox.number{
                property_tag = 275,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = 0.98,
                    max = 1.02,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=4},
                    },
                },
                ui_name = jbox.ui_text("Osc 2 Stretch"),
            },
            osc3_stretch = jbox.number{
                property_tag = 276,
                default = 0.5,
                ui_type = jbox.ui_linear{
                    min = 0.98,
                    max = 1.02,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=4},
                    },
                },
                ui_name = jbox.ui_text("Osc 3 Stretch"),
            },
            drift_amount = jbox.number{
                property_tag = 277,
                default = 64,
                steps = 128,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
                ui_name = jbox.ui_text("Drift Amount"),
            },
        },
    },
    rtc_owner = {
        properties = {
            instance = jbox.native_object{
                property_tag = 278,
                default = {"Instance", {}}
            },
        }
    },
    rt_owner = {
        properties = {
            gate_led = jbox.number{
                property_tag = 279,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Gate LED"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            rate_led = jbox.number{
                property_tag = 280,
                default = 0,
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
                ui_name = jbox.ui_text("Rate LED"),
            },
            external_led = jbox.number{
                property_tag = 281,
                default = 0,
                steps = 10,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 9,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
                ui_name = jbox.ui_text("External LED"),
            },
        }
    }
}

midi_implementation_chart = {
    midi_cc_chart = {
        [4]  = "/custom_properties/lfo_rate_normal",
        [67]  = "/custom_properties/lfo_sync",
        [5]  = "/custom_properties/glide_rate",
        [68]  = "/custom_properties/mw_source",
        [69]  = "/custom_properties/mw_destination",
        [70]  = "/custom_properties/mw_shaping",
        [14]  = "/custom_properties/mw_amount",
        [71]  = "/custom_properties/on_source",
        [72]  = "/custom_properties/on_destination",
        [73]  = "/custom_properties/on_shaping",
        [8]  = "/custom_properties/on_amount",
        [33]  = "/custom_properties/osc1_wave",
        [77]  = "/custom_properties/one_two_sync",
        [10]  = "/custom_properties/osc2_freq_normal",
        [34]  = "/custom_properties/osc2_wave",
        [12]  = "/custom_properties/osc3_freq_normal",
        [13]  = "/custom_properties/osc3_wave",
        [78]  = "/custom_properties/three_one_fm",
        [15]  = "/custom_properties/osc1_mix",
        [82]  = "/custom_properties/osc1_on",
        [16]  = "/custom_properties/osc2_mix",
        [83]  = "/custom_properties/osc2_on",
        [17]  = "/custom_properties/osc3_mix",
        [84]  = "/custom_properties/osc3_on",
        [18]  = "/custom_properties/noise_mix",
        [85]  = "/custom_properties/noise_on",
        [19]  = "/custom_properties/cutoff",
        [20]  = "/custom_properties/spacing",
        [21]  = "/custom_properties/resonance",
        [22]  = "/custom_properties/kb_cont_amount",
        [86]  = "/custom_properties/mode",
        [23]  = "/custom_properties/filter_attack",
        [24]  = "/custom_properties/filter_decay",
        [25]  = "/custom_properties/filter_sustain",
        [26]  = "/custom_properties/filter_release",
        [27]  = "/custom_properties/filter_amount",
        [28]  = "/custom_properties/volume_attack",
        [29]  = "/custom_properties/volume_decay",
        [30]  = "/custom_properties/volume_sustain",
        [31]  = "/custom_properties/volume_release",
        [7]  = "/custom_properties/master_volume",
        [58]  = "/custom_properties/osc2_freq_sensitivity",
        [59]  = "/custom_properties/osc3_freq_sensitivity",
        [61]  = "/custom_properties/glide_on",
        [60]  = "/custom_properties/release_on",
        [35]  = "/custom_properties/pitch_range",
        [36]  = "/custom_properties/pitch_bend",
        [37]  = "/custom_properties/mod_wheel",
        [39]  = "/custom_properties/lfo_rate_synced",
        [40]  = "/custom_properties/fine_tune",
        [41]  = "/custom_properties/osc1_octave",
        [42]  = "/custom_properties/osc2_freq_sensitive",
        [43]  = "/custom_properties/osc2_freq_semitones",
        [44]  = "/custom_properties/osc2_octave",
        [45]  = "/custom_properties/osc3_freq_sensitive",
        [46]  = "/custom_properties/osc3_freq_semitones",
        [47]  = "/custom_properties/osc3_octave",
        [48]  = "/custom_properties/three_kb_control",
        [49]  = "/custom_properties/three_frequency",
        [50]  = "/custom_properties/resonance_compensation",
        [51]  = "/custom_properties/mw_pgm_source",
        [52]  = "/custom_properties/mw_pgm_dest",
        [53]  = "/custom_properties/mw_pgm_shaping",
        [54]  = "/custom_properties/on_pgm_source",
        [55]  = "/custom_properties/on_pgm_dest",
        [56]  = "/custom_properties/on_pgm_shaping",
        [57]  = "/custom_properties/lp_poles",
        [62]  = "/custom_properties/hp_poles",
        [63]  = "/custom_properties/filter_circuit",
        [65]  = "/custom_properties/noise_circuit",
        [66]  = "/custom_properties/gate",
        [74]  = "/custom_properties/kb_mode",
    }
}

remote_implementation_chart = {
    ["/custom_properties/pitch_range"] = { internal_name = "Pitch Bend Range", short_ui_name = jbox.ui_text("Range"), shortest_ui_name = jbox.ui_text("PWR")},
    ["/custom_properties/pitch_bend"] = { internal_name = "Pitch Bend", short_ui_name = jbox.ui_text("PB"), shortest_ui_name = jbox.ui_text("PB")},
    ["/custom_properties/mod_wheel"] = { internal_name = "Mod Wheel", short_ui_name = jbox.ui_text("MW"), shortest_ui_name = jbox.ui_text("MW")},
    ["/custom_properties/lfo_rate_normal"] = { internal_name = "LFO Rate", short_ui_name = jbox.ui_text("Rate"), shortest_ui_name = jbox.ui_text("LFOR")},
    ["/custom_properties/lfo_rate_synced"] = { internal_name = "LFO Rate Synced", short_ui_name = jbox.ui_text("Synced"), shortest_ui_name = jbox.ui_text("LFOS")},
    ["/custom_properties/lfo_sync"] = { internal_name = "LFO Sync", short_ui_name = jbox.ui_text("LFO Sync"), shortest_ui_name = jbox.ui_text("LSyn")},
    ["/custom_properties/fine_tune"] = { internal_name = "Fine Tune", short_ui_name = jbox.ui_text("Tune"), shortest_ui_name = jbox.ui_text("Tune")},
    ["/custom_properties/glide_rate"] = { internal_name = "Glide Rate", short_ui_name = jbox.ui_text("Glide"), shortest_ui_name = jbox.ui_text("Glid")},
    ["/custom_properties/mw_source"] = { internal_name = "Mod Wheel Source", short_ui_name = jbox.ui_text("MW Src"), shortest_ui_name = jbox.ui_text("MSrc")},
    ["/custom_properties/mw_destination"] = { internal_name = "Mod Wheel Destination", short_ui_name = jbox.ui_text("MW Dest"), shortest_ui_name = jbox.ui_text("MDes")},
    ["/custom_properties/mw_shaping"] = { internal_name = "Mod Wheel Shaping", short_ui_name = jbox.ui_text("MW Shape"), shortest_ui_name = jbox.ui_text("MShp")},
    ["/custom_properties/mw_amount"] = { internal_name = "Mod Wheel Amount", short_ui_name = jbox.ui_text("MW Amt"), shortest_ui_name = jbox.ui_text("MAmt")},
    ["/custom_properties/on_source"] = { internal_name = "On Source", short_ui_name = jbox.ui_text("On Src"), shortest_ui_name = jbox.ui_text("OSrc")},
    ["/custom_properties/on_destination"] = { internal_name = "On Destination", short_ui_name = jbox.ui_text("On Dest"), shortest_ui_name = jbox.ui_text("ODes")},
    ["/custom_properties/on_shaping"] = { internal_name = "On Shaping", short_ui_name = jbox.ui_text("Shaping"), shortest_ui_name = jbox.ui_text("OShp")},
    ["/custom_properties/on_amount"] = { internal_name = "On Amount", short_ui_name = jbox.ui_text("On Amt"), shortest_ui_name = jbox.ui_text("OAmt")},
    ["/custom_properties/osc1_octave"] = { internal_name = "Osc 1 Octave", short_ui_name = jbox.ui_text("OSC1 Oct"), shortest_ui_name = jbox.ui_text("Oct1")},
    ["/custom_properties/osc1_wave"] = { internal_name = "Osc 1 Wave", short_ui_name = jbox.ui_text("OSC1 Wav"), shortest_ui_name = jbox.ui_text("Wav1")},
    ["/custom_properties/one_two_sync"] = { internal_name = "Osc 1 - Osc 2 Sync", short_ui_name = jbox.ui_text("Sync 1-2"), shortest_ui_name = jbox.ui_text("OSyn")},
    ["/custom_properties/osc2_freq_normal"] = { internal_name = "Osc 2 Frequency", short_ui_name = jbox.ui_text("OSC2 Fre"), shortest_ui_name = jbox.ui_text("Fre2")},
    ["/custom_properties/osc2_freq_sensitive"] = { internal_name = "Osc 2 Frequency Fine", short_ui_name = jbox.ui_text("OSC2 Frf"), shortest_ui_name = jbox.ui_text("Frf2")},
    ["/custom_properties/osc2_freq_semitones"] = { internal_name = "Osc 2 Frequency Semi", short_ui_name = jbox.ui_text("OSC2 Frs"), shortest_ui_name = jbox.ui_text("Frs2")},
    ["/custom_properties/osc2_octave"] = { internal_name = "Osc 2 Octave", short_ui_name = jbox.ui_text("OSC2 Oct"), shortest_ui_name = jbox.ui_text("Oct2")},
    ["/custom_properties/osc2_wave"] = { internal_name = "Osc 2 Wave", short_ui_name = jbox.ui_text("OSC2 Wav"), shortest_ui_name = jbox.ui_text("Wav2")},
    ["/custom_properties/osc3_freq_normal"] = { internal_name = "Osc 3 Frequency", short_ui_name = jbox.ui_text("OSC3 Fre"), shortest_ui_name = jbox.ui_text("Fre3")},
    ["/custom_properties/osc3_freq_sensitive"] = { internal_name = "Osc 3 Frequency Fine", short_ui_name = jbox.ui_text("OSC3 Frf"), shortest_ui_name = jbox.ui_text("Frf3")},
    ["/custom_properties/osc3_freq_semitones"] = { internal_name = "Osc 3 Frequency Semi", short_ui_name = jbox.ui_text("OSC3 Frs"), shortest_ui_name = jbox.ui_text("Frs3")},
    ["/custom_properties/osc3_octave"] = { internal_name = "Osc 3 Octave", short_ui_name = jbox.ui_text("OSC3 Oct"), shortest_ui_name = jbox.ui_text("Oct3")},
    ["/custom_properties/osc3_wave"] = { internal_name = "Osc 3 Wave", short_ui_name = jbox.ui_text("OSC3 Wav"), shortest_ui_name = jbox.ui_text("Wav3")},
    ["/custom_properties/three_one_fm"] = { internal_name = "Osc 3 - Osc 1 FM", short_ui_name = jbox.ui_text("FM 3-1"), shortest_ui_name = jbox.ui_text("FM")},
    ["/custom_properties/three_kb_control"] = { internal_name = "Osc 3 KB Control", short_ui_name = jbox.ui_text("KB Cont"), shortest_ui_name = jbox.ui_text("KB 3")},
    ["/custom_properties/three_frequency"] = { internal_name = "Osc 3 Frequency Range", short_ui_name = jbox.ui_text("Range 3"), shortest_ui_name = jbox.ui_text("Rang")},
    ["/custom_properties/osc1_mix"] = { internal_name = "Osc 1 Volume", short_ui_name = jbox.ui_text("OSC1 Amt"), shortest_ui_name = jbox.ui_text("Amt1")},
    ["/custom_properties/osc1_on"] = { internal_name = "Osc 1 On", short_ui_name = jbox.ui_text("OSC1"), shortest_ui_name = jbox.ui_text("On1")},
    ["/custom_properties/osc2_mix"] = { internal_name = "Osc 2 Volume", short_ui_name = jbox.ui_text("OSC2 Amt"), shortest_ui_name = jbox.ui_text("Amt2")},
    ["/custom_properties/osc2_on"] = { internal_name = "Osc 2 On", short_ui_name = jbox.ui_text("OSC2"), shortest_ui_name = jbox.ui_text("On2")},
    ["/custom_properties/osc3_mix"] = { internal_name = "Osc 3 Volume", short_ui_name = jbox.ui_text("OSC3 Amt"), shortest_ui_name = jbox.ui_text("Amt3")},
    ["/custom_properties/osc3_on"] = { internal_name = "Osc 3 On", short_ui_name = jbox.ui_text("OSC3"), shortest_ui_name = jbox.ui_text("On3")},
    ["/custom_properties/noise_mix"] = { internal_name = "Noise Volume", short_ui_name = jbox.ui_text("Noise Am"), shortest_ui_name = jbox.ui_text("AmtN")},
    ["/custom_properties/noise_on"] = { internal_name = "Noise On", short_ui_name = jbox.ui_text("Noise"), shortest_ui_name = jbox.ui_text("OnN")},
    ["/custom_properties/cutoff"] = { internal_name = "Cutoff", short_ui_name = jbox.ui_text("Cutoff"), shortest_ui_name = jbox.ui_text("Freq")},
    ["/custom_properties/spacing"] = { internal_name = "Spacing", short_ui_name = jbox.ui_text("Spacing"), shortest_ui_name = jbox.ui_text("Spac")},
    ["/custom_properties/resonance"] = { internal_name = "Resonance", short_ui_name = jbox.ui_text("Reso"), shortest_ui_name = jbox.ui_text("Reso")},
    ["/custom_properties/resonance_compensation"] = { internal_name = "Resonance Compensation", short_ui_name = jbox.ui_text("Res Comp"), shortest_ui_name = jbox.ui_text("ResC")},
    ["/custom_properties/kb_cont_amount"] = { internal_name = "Keyboard Control Amount", short_ui_name = jbox.ui_text("KBConAmt"), shortest_ui_name = jbox.ui_text("KBAm")},
    ["/custom_properties/mode"] = { internal_name = "Filter Mode", short_ui_name = jbox.ui_text("Mode"), shortest_ui_name = jbox.ui_text("Mode")},
    ["/custom_properties/filter_attack"] = { internal_name = "Filter Attack", short_ui_name = jbox.ui_text("Filt A"), shortest_ui_name = jbox.ui_text("FilA")},
    ["/custom_properties/filter_decay"] = { internal_name = "Filter Decay", short_ui_name = jbox.ui_text("Filt D"), shortest_ui_name = jbox.ui_text("FilD")},
    ["/custom_properties/filter_sustain"] = { internal_name = "Filter Sustain", short_ui_name = jbox.ui_text("Filt S"), shortest_ui_name = jbox.ui_text("FilS")},
    ["/custom_properties/filter_release"] = { internal_name = "Filter Release", short_ui_name = jbox.ui_text("Filt R"), shortest_ui_name = jbox.ui_text("FilR")},
    ["/custom_properties/filter_amount"] = { internal_name = "Amount to Filter", short_ui_name = jbox.ui_text("Filt Amt"), shortest_ui_name = jbox.ui_text("Amt")},
    ["/custom_properties/volume_attack"] = { internal_name = "Volume Attack", short_ui_name = jbox.ui_text("Vol A"), shortest_ui_name = jbox.ui_text("VolA")},
    ["/custom_properties/volume_decay"] = { internal_name = "Volume Decay", short_ui_name = jbox.ui_text("Vol D"), shortest_ui_name = jbox.ui_text("VolD")},
    ["/custom_properties/volume_sustain"] = { internal_name = "Volume Sustain", short_ui_name = jbox.ui_text("Vol S"), shortest_ui_name = jbox.ui_text("VolS")},
    ["/custom_properties/volume_release"] = { internal_name = "Volume Release", short_ui_name = jbox.ui_text("Vol R"), shortest_ui_name = jbox.ui_text("VolR")},
    ["/custom_properties/master_volume"] = { internal_name = "Master Volume", short_ui_name = jbox.ui_text("Volume"), shortest_ui_name = jbox.ui_text("Vol")},
    ["/custom_properties/mw_pgm_source"] = { internal_name = "MW PGM Source", short_ui_name = jbox.ui_text("MW PGM S"), shortest_ui_name = jbox.ui_text("MPS")},
    ["/custom_properties/mw_pgm_dest"] = { internal_name = "MW PGM Destination", short_ui_name = jbox.ui_text("MW PGM D"), shortest_ui_name = jbox.ui_text("MPD")},
    ["/custom_properties/mw_pgm_shaping"] = { internal_name = "MW PGM Shaping", short_ui_name = jbox.ui_text("MW PGM H"), shortest_ui_name = jbox.ui_text("MPH")},
    ["/custom_properties/on_pgm_source"] = { internal_name = "On PGM Source", short_ui_name = jbox.ui_text("On PGM S"), shortest_ui_name = jbox.ui_text("OPS")},
    ["/custom_properties/on_pgm_dest"] = { internal_name = "On PGM Destination", short_ui_name = jbox.ui_text("On PGM D"), shortest_ui_name = jbox.ui_text("OPD")},
    ["/custom_properties/on_pgm_shaping"] = { internal_name = "On PGM Shaping", short_ui_name = jbox.ui_text("On PGM H"), shortest_ui_name = jbox.ui_text("OPH")},
    ["/custom_properties/lp_poles"] = { internal_name = "Low Pass Poles", short_ui_name = jbox.ui_text("LP Poles"), shortest_ui_name = jbox.ui_text("LPP")},
    ["/custom_properties/hp_poles"] = { internal_name = "High Pass Poles", short_ui_name = jbox.ui_text("HP Poles"), shortest_ui_name = jbox.ui_text("HPP")},
    ["/custom_properties/filter_circuit"] = { internal_name = "Filter Circuit", short_ui_name = jbox.ui_text("Filter C"), shortest_ui_name = jbox.ui_text("FC")},
    ["/custom_properties/noise_circuit"] = { internal_name = "Noise Circuit", short_ui_name = jbox.ui_text("Noise C"), shortest_ui_name = jbox.ui_text("NC")},
    ["/custom_properties/gate"] = { internal_name = "Gate Source", short_ui_name = jbox.ui_text("Gate Src"), shortest_ui_name = jbox.ui_text("GSrc")},
    ["/custom_properties/kb_mode"] = { internal_name = "Keyboard Mode", short_ui_name = jbox.ui_text("KB Mode"), shortest_ui_name = jbox.ui_text("KBMd")},
    ["/custom_properties/osc2_freq_sensitivity"] = { internal_name = "Osc 2 Frequency Mode", short_ui_name = jbox.ui_text("OSC2 Md"), shortest_ui_name = jbox.ui_text("2Md")},
    ["/custom_properties/osc3_freq_sensitivity"] = { internal_name = "Osc 3 Frequency Mode", short_ui_name = jbox.ui_text("OSC3 Md"), shortest_ui_name = jbox.ui_text("3Md")},
    ["/custom_properties/glide_on"] = { internal_name = "Glide On", short_ui_name = jbox.ui_text("Gld On"), shortest_ui_name = jbox.ui_text("Gld")},
    ["/custom_properties/release_on"] = { internal_name = "Release On", short_ui_name = jbox.ui_text("Rel On"), shortest_ui_name = jbox.ui_text("Rel")},
}

ui_groups = {
    {
        ui_name = jbox.ui_text("LFO"),
        properties = {
            "/custom_properties/rate_led",
            "/custom_properties/lfo_rate_normal",
            "/custom_properties/lfo_rate_synced",
            "/custom_properties/lfo_sync",
        }
    },
    {
        ui_name = jbox.ui_text("MW Mod Bus"),
        properties = {
            "/custom_properties/mw_source",
            "/custom_properties/mw_destination",
            "/custom_properties/mw_shaping",
            "/custom_properties/mw_amount",
        }
    },
    {
        ui_name = jbox.ui_text("On Mod Bus"),
        properties = {
            "/custom_properties/on_source",
            "/custom_properties/on_destination",
            "/custom_properties/on_shaping",
            "/custom_properties/on_amount",
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 1"),
        properties = {
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 2"),
        properties = {
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 3"),
        properties = {
        }
    },
    {
        ui_name = jbox.ui_text("Mixer"),
        properties = {
            "/custom_properties/external_led",
            "/custom_properties/osc1_mix",
            "/custom_properties/osc1_on",
            "/custom_properties/osc2_mix",
            "/custom_properties/osc2_on",
            "/custom_properties/osc3_mix",
            "/custom_properties/osc3_on",
            "/custom_properties/noise_mix",
            "/custom_properties/noise_on",
        }
    },
    {
        ui_name = jbox.ui_text("Filter"),
        properties = {
            "/custom_properties/cutoff",
            "/custom_properties/spacing",
            "/custom_properties/resonance",
            "/custom_properties/resonance_compensation",
            "/custom_properties/kb_cont_amount",
            "/custom_properties/mode",
        }
    },
    {
        ui_name = jbox.ui_text("Filter Envelope"),
        properties = {
            "/custom_properties/filter_attack",
            "/custom_properties/filter_decay",
            "/custom_properties/filter_sustain",
            "/custom_properties/filter_release",
            "/custom_properties/filter_amount",
        }
    },
    {
        ui_name = jbox.ui_text("Volume Envelope"),
        properties = {
            "/custom_properties/volume_attack",
            "/custom_properties/volume_decay",
            "/custom_properties/volume_sustain",
            "/custom_properties/volume_release",
            "/custom_properties/master_volume",
        }
    },
    {
        ui_name = jbox.ui_text("MW Programmer"),
        properties = {
            "/custom_properties/mw_pgm_source",
            "/custom_properties/mw_pgm_dest",
            "/custom_properties/mw_pgm_shaping",
        }
    },
    {
        ui_name = jbox.ui_text("On Programmer"),
        properties = {
            "/custom_properties/on_pgm_source",
            "/custom_properties/on_pgm_dest",
            "/custom_properties/on_pgm_shaping",
        }
    },
    {
        ui_name = jbox.ui_text("Filter Programmer"),
        properties = {
            "/custom_properties/lp_poles",
            "/custom_properties/hp_poles",
            "/custom_properties/filter_circuit",
        }
    },
    {
        ui_name = jbox.ui_text("Global Programmer"),
        properties = {
            "/custom_properties/noise_circuit",
            "/custom_properties/gate",
            "/custom_properties/kb_mode",
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 2"),
        properties = {
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 3"),
        properties = {
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 1"),
        properties = {
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 2"),
        properties = {
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 3"),
        properties = {
        }
    },
}

audio_inputs = {
    audio_in_external = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input External")
    },
}

audio_outputs = {
    audio_out_left = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left")
    },
    audio_out_right = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right")
    },
}

cv_inputs = {
    cv_in_gate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate")
    },
    cv_in_note = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note")
    },
    cv_in_pitch = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pitch")
    },
    cv_in_mw = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input MW")
    },
    cv_in_pressure = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pressure")
    },
    cv_in_mod1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Mod 1")
    },
    cv_in_mod2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Mod 2")
    },
    cv_in_cutoff = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Cutoff")
    },
    cv_in_resonance = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Resonance")
    },
    cv_in_lfo_rate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input LFO Rate")
    },
    cv_in_lfo_sync = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input LFO Sync")
    },
    cv_in_lfo_s_h_src = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input LFO S+H Source")
    },
    cv_in_lfo_s_h_trig = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input LFO S+H Trigger")
    },
    cv_in_osc1_wave = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input OSC 1 Wave")
    },
    cv_in_osc2_wave = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input OSC 2 Wave")
    },
    cv_in_osc3_wave = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input OSC 3 Wave")
    },
    cv_in_rel_on = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Release On")
    },
    cv_in_env_rate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope Rate")
    },
    cv_in_pan = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pan")
    },
    cv_in_vol = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Master Volume")
    },
    cv_in_sustain = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Sustain")
    },
}

cv_outputs = {
    cv_out_gate = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate")
    },
    cv_out_note = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note")
    },
    cv_out_pitch = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Pitch")
    },
    cv_out_mw = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output MW")
    },
    cv_out_pressure = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Pressure")
    },
    cv_out_mw_bus = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output MW Bus")
    },
    cv_out_on_bus = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output On Bus")
    },
    cv_out_tri = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Tri")
    },
    cv_out_square = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Square")
    },
    cv_out_s_h = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output S+H")
    },
    cv_out_s_h_filt = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output S+H Filtered")
    },
    cv_out_filt_env = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Filter Envelope")
    },
    cv_out_vol_env = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Volume Envelope")
    },
    cv_out_sustain = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Sustain")
    },
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_left",
    right = "/audio_outputs/audio_out_right",
}

jbox.add_stereo_instrument_routing_hint{
    left_output = "/audio_outputs/audio_out_left",
    right_output = "/audio_outputs/audio_out_right",
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_left",
    right = "/audio_outputs/audio_out_right",
    auto_route_enable = true,
}

jbox.set_effect_auto_bypass_routing {
    {"/audio_inputs/audio_in_external", "/audio_outputs/audio_out_left"},
    {"/audio_inputs/audio_in_external", "/audio_outputs/audio_out_right"},
}

jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_inputs/cv_in_gate",
    auto_route_enable = true
}

jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_inputs/cv_in_note",
    auto_route_enable = true
}

jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_inputs/cv_in_pitch",
    auto_route_enable = true
}

jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_inputs/cv_in_mw",
    auto_route_enable = true
}

