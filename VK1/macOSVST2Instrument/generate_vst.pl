# Copyright 2016 Blamsoft, Inc.

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;

my $hdgui_lua = "./hdgui.lua";
my $vstxsynth_cpp = "./VK-1 Viking Synthesizer/vstxsynth.cpp";
my $bridge_h = "./VK-1 Viking Synthesizer/bridge.h";
my $bridge_mm = "./VK-1 Viking Synthesizer/bridge.mm";
my $viewcontroller_swift = "./VK-1 Viking Synthesizer/VSTViewController.swift";

my $dir = cwd();
$dir =~ /Blamsoft\/(\w*)\/AudioUnit/;
my $directory_name = $1;

my $errors = 0;
sub error {
	print "Error: $_[0]";
	$errors++;
}

sub abort_check {
	if ($errors) {
		print "$errors errors found\n";
		exit 1;
	}
}

############################################### Parse hdgui
my @hdgui = ();

open (MYFILE, $hdgui_lua);
while (<MYFILE>) {
	chomp;
	push @hdgui, $_;
}
close MYFILE;

my $scope = 0;

my $cur_type = "";
my $cur_c_type = "";
my $cur_value_switch = "";
my $cur_property = "";
my $cur_ui_group = "";
my $cur_audio_input = "";
my $cur_audio_output = "";
my $cur_cv_input = "";
my $cur_cv_output = "";
my %properties = ();
my %value_switches = ();
my %ui_groups = ();
my %audio_inputs = ();
my %audio_outputs = ();
my %cv_inputs = ();
my %cv_outputs = ();
my @property_keys = ();
my @audio_input_keys = ();
my @audio_output_keys = ();
my @cv_input_keys = ();
my @cv_output_keys = ();
my $lcd = false;
my %specified_ccs = ();
my $value_switch_index;

foreach my $line (@hdgui) {
	if ($scope eq 2) {
		if ($line =~ /jbox\.(\w*)/) {
			if ($1 eq "toggle_button") {
				$cur_type = "boolean";
				$cur_c_type = "bool";
			}
			elsif ($1 eq "momentary_button") {
				$cur_type = "boolean";
				$cur_c_type = "bool";
			}
			elsif ($1 eq "value_display") {
				$cur_type = "number";
				$cur_c_type = "int";
			}
			elsif ($1 eq "popup_button") {
				$cur_type = "number";
				$cur_c_type = "int";
			}
			elsif ($1 eq "step_button") {
				$cur_type = "number";
				$cur_c_type = "int";
			}
			elsif ($1 eq "analog_knob" 
			    or $1 eq "zero_snap_knob") {
				$cur_type = "number";
				$cur_c_type = "float";
			}
			elsif ($1 eq "float") {
				$cur_type = "number";
				$cur_c_type = "float";
			}
			elsif ($1 eq "pitch_wheel") {
				$cur_type = "number";
				$cur_c_type = "float";
			}
			elsif ($1 eq "sequence_fader") {
				$cur_type = "number";
				$cur_c_type = "int";
			}
			elsif ($1 eq "sequence_meter") {
				$cur_type = "number";
				$cur_c_type = "int";
			}
			elsif ($1 eq "device_name"
			    || $1 eq "patch_browse_group"
			    || $1 eq "patch_name"
				|| $1 eq "audio_input_socket"
				|| $1 eq "audio_output_socket"
				|| $1 eq "cv_input_socket"
				|| $1 eq "cv_trim_knob"
				|| $1 eq "cv_output_socket"
				|| $1 eq "placeholder"
			    || $1 eq "up_down_button") {
				$cur_type = $1;
			}
			else {
				error("gui object $1 is not supported\n");
			}
		}
		if ($line =~ /ui_group\s*=\s*"([\w\s]*)"/) {
			$cur_ui_group = $1;
			if (!$ui_groups{$cur_ui_group}) {
				@{$ui_groups{$cur_ui_group}} = ();
			}
		}
		if ($line =~ /-- LCD/) {
			$lcd = true;
		}
	}
	else {
		if ($line =~ /value_switch\s*=\s*"\/custom_properties\/(\w*)"/) {
			$value_switches{$1} = true;
			$cur_value_switch = $1;
			$value_switch_index = 0;
		}
		if ($line =~ /value\s*=\s*"\/custom_properties\/(\w*)"/ and $scope eq 3) {
			$cur_property = $1;
			if ($cur_type =~ /cv_input/) {
				push @{$cv_inputs{$cur_cv_input}{properties}}, $cur_property;
			}
			elsif (!$properties{$cur_property}) {
				push @property_keys, $cur_property;
				push @{$ui_groups{$cur_ui_group}}, $cur_property;
				$properties{$cur_property}{ui_group} = $cur_ui_group;
				$properties{$cur_property}{type} = $cur_type;
				$properties{$cur_property}{c_type} = $cur_c_type;
				$properties{$cur_property}{units} = "";
				$cur_type = "";
				$cur_c_type = "";
				@{$properties{$cur_property}{ui_selector}} = ();
			}
		}
		if ($line =~ /^\s*"\/custom_properties\/(\w*)"/ and $scope eq 4) {
			$cur_property = $1;
			if (!$properties{$cur_property}) {
				push @property_keys, $cur_property;
				push @{$ui_groups{$cur_ui_group}}, $cur_property;
				$properties{$cur_property}{ui_group} = $cur_ui_group;
				$properties{$cur_property}{type} = $cur_type;
				$properties{$cur_property}{c_type} = $cur_c_type;
				$properties{$cur_property}{units} = "";
				$properties{$cur_property}{value_switch} = $cur_value_switch;
				@{$properties{$cur_property}{ui_selector}} = ();
			}
			push @{$properties{$cur_property}{value_switch_indices}}, $value_switch_index;
			$value_switch_index++;
		}
		if ($line =~ /socket\s*=\s*"\/audio_inputs\/(\w*)"/) {
			$cur_audio_input = $1;
			if (!$audio_inputs{$cur_audio_input}) {
				push @audio_input_keys, $cur_audio_input;
				$audio_inputs{$cur_audio_input}{type} = $cur_type;
			}
		}
		if ($line =~ /socket\s*=\s*"\/audio_outputs\/(\w*)"/) {
			$cur_audio_output = $1;
			if (!$audio_outputs{$cur_audio_output}) {
				push @audio_output_keys, $cur_audio_output;
				$audio_outputs{$cur_audio_output}{type} = $cur_type;
			}
		}
		if ($line =~ /socket\s*=\s*"\/cv_inputs\/(\w*)"/) {
			$cur_cv_input = $1;
			if (!$cv_inputs{$cur_cv_input}) {
				push @cv_input_keys, $cur_cv_input;
				$cv_inputs{$cur_cv_input}{type} = $cur_type;
			}
		}
		if ($line =~ /socket\s*=\s*"\/cv_outputs\/(\w*)"/) {
			$cur_cv_output = $1;
			if (!$cv_outputs{$cur_cv_output}) {
				push @cv_output_keys, $cur_cv_output;
				$cv_outputs{$cur_cv_output}{type} = $cur_type;
			}
		}
		if ($line =~ /-- ui_name\s*=\s*"([\w\s\/+-]*)"/) {
			if (length($1) > 64) {
				error("\"$1\" is longer than 64 characters\n");
			}
			my $ui_name = $1;
			if ($cur_type =~ /audio_input/) {
				$audio_inputs{$cur_audio_input}{ui_name} = $ui_name;
			}
			elsif ($cur_type =~ /audio_output/) {
				$audio_outputs{$cur_audio_output}{ui_name} = $ui_name;
			}
			elsif ($cur_type =~ /cv_input/) {
				$cv_inputs{$cur_cv_input}{ui_name} = $ui_name;
			}
			elsif ($cur_type =~ /cv_output/) {
				$cv_outputs{$cur_cv_output}{ui_name} = $ui_name;
			}
			else {
				$properties{$cur_property}{ui_name} = $ui_name;
			}
		}
		if ($line =~ /-- short_ui_name\s*=\s*"([\w\s\/+-]*)"/) {
			if (length($1) > 8) {
				error("\"$1\" is longer than 8 characters\n");
			}
			$properties{$cur_property}{short_ui_name} = $1;
		}
		if ($line =~ /-- shortest_ui_name\s*=\s*"([\w\s\/+-]*)"/) {
			if (length($1) > 4) {
				error("\"$1\" is longer than 4 characters\n");
			}
			$properties{$cur_property}{shortest_ui_name} = $1;
		}
		if ($line =~ /-- default\s*=\s*([\w.]*)/) {
			$properties{$cur_property}{default} = $1;
		}
		if ($line =~ /-- ui_selector_text\s*=\s*"([\w\s\-\/'.+:]*)"/) {
			push @{$properties{$cur_property}{ui_selector}}, $1;
			$properties{$cur_property}{c_type} = "int";
		}
		if ($line =~ /-- min\s*=\s*([.\w-]*)/) {
			$properties{$cur_property}{min} = $1;
		}
		if ($line =~ /-- max\s*=\s*([.\w-]*)/) {
			$properties{$cur_property}{max} = $1;
		}
		if ($line =~ /-- stepped\s*=\s*true/) {
			$properties{$cur_property}{c_type} = "int";
		}
		if ($line =~ /-- decimals\s*=\s*([\w-]*)/) {
			if ($1 eq 0 and !$properties{$cur_property}{data_to_gui}) {
				$properties{$cur_property}{c_type} = "int";
			}
			else {
				$properties{$cur_property}{c_type} = "float";
			}
			$properties{$cur_property}{decimals} = $1;
		}
		if ($line =~ /-- data_to_gui\s*=\s*(.*)/) {
			$properties{$cur_property}{data_to_gui} = $1;
			$properties{$cur_property}{c_type} = "float";
		}
		if ($line =~ /-- gui_to_data\s*=\s*(.*)/) {
			$properties{$cur_property}{gui_to_data} = $1;
			$properties{$cur_property}{c_type} = "float";
		}
		if ($line =~ /-- units\s*=\s*"(\w*)"/) {
			$properties{$cur_property}{units} = $1;
		}
		if ($line =~ /-- ui_type\s*=\s*(\w*)/) {
			$properties{$cur_property}{ui_type} = $1;
		}
		if ($line =~ /-- crossfade\s*=\s*([0-9.]*)\s*ms/) {
			$properties{$cur_property}{crossfade} = 1000/$1;
		}
		if ($line =~ /-- iir\s*=\s*([0-9.]*)/) {
			$properties{$cur_property}{iir} = $1;
		}
		if ($line =~ /-- rt_owner\s*=\s*true/) {
			$properties{$cur_property}{rt_owner} = true;
		}
		if ($line =~ /-- performance\s*=\s*(\w*)/) {
			$properties{$cur_property}{type} = "performance_$1";
			$properties{$cur_property}{performance} = true;
		}
		if ($line =~ /-- midi_cc\s*=\s*(\d*)/) {
			$properties{$cur_property}{midi_cc} = $1;
			$specified_ccs{$1} = true;
		}
		if ($line =~ /-- midi_cc\s*=\s*none/i) {
			$properties{$cur_property}{midi_cc} = "none";
		}
		if ($line =~ /-- au_ui_type\s*=\s*"([\w\s\/+-]*)"/) {
			$properties{$cur_property}{au_ui_type} = $1;
		}
		if ($line =~ /-- update_behavior\s*=\s*"([\w\s\/+-]*)"/) {
			$properties{$cur_property}{update_behavior} = $1;
		}
		if ($line =~ /-- au_read_write\s*=\s*false/) {
			$properties{$cur_property}{au_read_write} = false;
		}
		else {
			$properties{$cur_property}{au_read_write} = true;
		}
	}
	my @characters = split(//, $line);
	foreach my $char (@characters) {
		if ($char eq "{") {
			$scope++;
		}
		elsif ($char eq "}") {
			$scope--;
		}  
	}
}

print "Generating...\n";

my $space4 = "    ";
my $space8 = "        ";
my $space12 = "            ";
my $space16 = "                ";
my $space20 = "                    ";

# Detect CV Modified Properties
my %cv_applied = ();
foreach my $cv_input (@cv_input_keys) {
	foreach my $cur_property (@{$cv_inputs{$cv_input}{properties}}) {
		$cv_applied{$cur_property} = true;
	}
}

############################################### Bridge h

open (MYFILE, $bridge_h);
my $header_done = false;
my $generated_section = false;
my @bridge_h_header = ();
my @bridge_h_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @bridge_h_header, $line;
	}
	elsif (!$generated_section) {
		push @bridge_h_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @bridge_h_generated = ();

my $property_num = 0;
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	push @bridge_h_generated, "#define $uppercase_name $property_num";
	$property_num++;
}
push @bridge_h_generated, "";
push @bridge_h_generated, "const int kNumParams = $property_num;";
push @bridge_h_generated, "";

push @bridge_h_generated, "\@interface bridge_t: NSObject {";
push @bridge_h_generated, "    void *mySynth;";
push @bridge_h_generated, "}";
push @bridge_h_generated, "";

foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @bridge_h_generated, "\@property float $cur_property;";
}

open (MYFILE, ">$bridge_h");
print MYFILE @bridge_h_header;
foreach my $line (@bridge_h_generated) {
	print MYFILE $line."\n";
}
print MYFILE @bridge_h_footer;
close MYFILE;

############################################### Bridge mm

open (MYFILE, $bridge_mm);
$header_done = false;
$generated_section = false;
my @bridge_mm_header = ();
my @bridge_mm_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @bridge_mm_header, $line;
	}
	elsif (!$generated_section) {
		push @bridge_mm_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @bridge_mm_generated = ();

push @bridge_mm_generated, "- (void) setParameterToDSPFromGUI: (int)index value:(float)value {";
push @bridge_mm_generated, "    if (mySynth == NULL) return;";
push @bridge_mm_generated, "    VstXSynth *synth = (VstXSynth*)mySynth;";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	push @bridge_mm_generated, $space4."if (index == $uppercase_name) { synth->setParameterAutomated(index, value); }";
}
push @bridge_mm_generated, "}";
push @bridge_mm_generated, "";

push @bridge_mm_generated, "- (void) setParameterToGUIFromDSP: (int)index value:(float)value {";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	push @bridge_mm_generated, $space8."if (index == $uppercase_name) self.$cur_property = value;";
}
push @bridge_mm_generated, "}";

open (MYFILE, ">$bridge_mm");
print MYFILE @bridge_mm_header;
foreach my $line (@bridge_mm_generated) {
	print MYFILE $line."\n";
}
print MYFILE @bridge_mm_footer;
close MYFILE;

############################################### VST C++

open (MYFILE, $vstxsynth_cpp);
$header_done = false;
$generated_section = false;
my @vstxsynth_cpp_header = ();
my @vstxsynth_cpp_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @vstxsynth_cpp_header, $line;
	}
	elsif (!$generated_section) {
		push @vstxsynth_cpp_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @vstxsynth_cpp_generated = ();

push @vstxsynth_cpp_generated, "// getParameterDisplay";
push @vstxsynth_cpp_generated, "void VstXSynth::getParameterDisplay(VstInt32 index, char* text) {";
push @vstxsynth_cpp_generated, $space4."switch (index) {";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	my $with_cv = "";
	if ($cv_applied{$cur_property}) {
        $with_cv = "_with_cv";
    }
	if ($properties{$cur_property}{au_ui_type} eq "none") {
	}
	elsif ($properties{$cur_property}{data_to_gui}) {
		my $data_to_gui = $properties{$cur_property}{data_to_gui};
		$data_to_gui =~ s/math\.//g;
		$data_to_gui =~ s/data_value/properties->$cur_property$with_cv/;
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: sprintf(text, \"%.$properties{$cur_property}{decimals}f\", $data_to_gui); break;";
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		my $num_choices = @{$properties{$cur_property}{ui_selector}};
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: {";
		my $choice_num = 0;
		foreach my $choice_name (@{$properties{$cur_property}{ui_selector}}) {
			push @vstxsynth_cpp_generated, $space8."if (properties->$cur_property == $choice_num) vst_strncpy(text, \"$choice_name\", kVstMaxParamStrLen);";
			$choice_num++;
		}
		push @vstxsynth_cpp_generated, $space8."break;";
		push @vstxsynth_cpp_generated, $space4."}";
	}
	elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
		# stepped knob or slider with names
		my $num_choices = @{$properties{$cur_property}{ui_selector}};
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: {";
		my $choice_num = 0;
		foreach my $choice_name (@{$properties{$cur_property}{ui_selector}}) {
			push @vstxsynth_cpp_generated, $space8."if (properties->$cur_property == $choice_num) vst_strncpy(text, \"$choice_name\", kVstMaxParamStrLen);";
			$choice_num++;
		}
		push @vstxsynth_cpp_generated, $space8."break;";
		push @vstxsynth_cpp_generated, $space4."}";
	}
	elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
		# stepped knob or slider without names
		if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: sprintf(text, \"%d\", properties->$cur_property + $properties{$cur_property}{min}); break;";
		}
		else {
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: sprintf(text, \"%d\", properties->$cur_property); break;";
		}
	}
	elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: sprintf(text, \"%.$properties{$cur_property}{decimals}f\", $range*properties->$cur_property$with_cv + $properties{$cur_property}{min}); break;";
	}
	else {
		error("$cur_property has au_ui_type $properties{$cur_property}{au_ui_type}\n");
	}
}
push @vstxsynth_cpp_generated, $space4."}";
push @vstxsynth_cpp_generated, "}";
push @vstxsynth_cpp_generated, "";

push @vstxsynth_cpp_generated, "// getParameterLabel";
push @vstxsynth_cpp_generated, "void VstXSynth::getParameterLabel(VstInt32 index, char* label) {";
push @vstxsynth_cpp_generated, $space4."switch (index) {";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	if ($properties{$cur_property}{units}) {
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: vst_strncpy(label, \"$properties{$cur_property}{units}\", kVstMaxParamStrLen); break;";
	}
	else {
		#push @vstxsynth_cpp_generated, $space4."case $uppercase_name: vst_strncpy(label, \"\", kVstMaxParamStrLen); break;";
	}
}
push @vstxsynth_cpp_generated, $space4."}";
push @vstxsynth_cpp_generated, "}";
push @vstxsynth_cpp_generated, "";

push @vstxsynth_cpp_generated, "// getParameterName";
push @vstxsynth_cpp_generated, "void VstXSynth::getParameterName(VstInt32 index, char* label) {";
push @vstxsynth_cpp_generated, $space4."switch (index) {";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	push @vstxsynth_cpp_generated, $space4."case $uppercase_name: vst_strncpy(label, \"$properties{$cur_property}{ui_name}\", kVstMaxParamStrLen); break;";
}
push @vstxsynth_cpp_generated, $space4."}";
push @vstxsynth_cpp_generated, "}";
push @vstxsynth_cpp_generated, "";

push @vstxsynth_cpp_generated, "// setDSPParameter";
push @vstxsynth_cpp_generated, "void VstXSynth::setDSPParameter(VstInt32 index, float value) {";
push @vstxsynth_cpp_generated, $space4."switch (index) {";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	my $with_cv = "";
	if ($cv_applied{$cur_property}) {
        $with_cv = "_with_cv";
    }
	if (@{$properties{$cur_property}{ui_selector}} or $properties{$cur_property}{type} eq "boolean" or $properties{$cur_property}{c_type} eq "int") {
		if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			#push @vstxsynth_cpp_generated, $space4."case $uppercase_name: properties->$cur_property$with_cv = (int)($range*value + 0.5f); break;";
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: properties->$cur_property$with_cv\_value = (int)($range*value + 0.5f) + $properties{$cur_property}{min}; break;";
        }
		else {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: properties->$cur_property$with_cv = (int)(($num_choices-1)*value + 0.5f); break;";
			if (!@{$properties{$cur_property}{ui_selector}} and $properties{$cur_property}{type} ne "boolean") {
				push @vstxsynth_cpp_generated, $space4."case $uppercase_name: properties->$cur_property\_value = (int)(($num_choices-1)*value + 0.5f); break;";
			}
		}
	}
	elsif ($properties{$cur_property}{gui_to_data}) {
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: properties->$cur_property$with_cv = value; break;";
	}
	elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		if ($properties{$cur_property}{iir}) {
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: properties->$cur_property$with_cv = value; break;";
		}
		else {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: {";
			push @vstxsynth_cpp_generated, $space4."    properties->$cur_property$with_cv = value;";
			push @vstxsynth_cpp_generated, $space4."    properties->$cur_property$with_cv\_value = (float)($properties{$cur_property}{min} + $range*value);";
			push @vstxsynth_cpp_generated, $space4."    break;";
			push @vstxsynth_cpp_generated, $space4."}";
		}
	}
	else {
		error("$cur_property not handled for property setDSPParameter");
	}
}
push @vstxsynth_cpp_generated, $space4."}";
push @vstxsynth_cpp_generated, "}";
push @vstxsynth_cpp_generated, "";

push @vstxsynth_cpp_generated, "// getParameter";
push @vstxsynth_cpp_generated, "float VstXSynth::getParameter(VstInt32 index) {";
push @vstxsynth_cpp_generated, $space4."float value = 0.0;";
push @vstxsynth_cpp_generated, $space4."switch (index) {";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	my $with_cv = "";
	if ($cv_applied{$cur_property}) {
        $with_cv = "_with_cv";
    }
	if (@{$properties{$cur_property}{ui_selector}} or $properties{$cur_property}{type} eq "boolean" or $properties{$cur_property}{c_type} eq "int") {
		if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: value = ((float)properties->$cur_property$with_cv\_value - $properties{$cur_property}{min})/($properties{$cur_property}{max} - $properties{$cur_property}{min}); break;";
        }
		else {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @vstxsynth_cpp_generated, $space4."case $uppercase_name: value = (float)properties->$cur_property$with_cv/($num_choices-1); break;";
			if (!@{$properties{$cur_property}{ui_selector}} and $properties{$cur_property}{type} ne "boolean") {
				push @vstxsynth_cpp_generated, $space4."case $uppercase_name: value = (float)properties->$cur_property\_value/($num_choices-1); break;";
			}
		}
	}
	elsif ($properties{$cur_property}{gui_to_data}) {
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: value = properties->$cur_property$with_cv; break;";
	}
	elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		push @vstxsynth_cpp_generated, $space4."case $uppercase_name: value = properties->$cur_property$with_cv; break;";
	}
	else {
		error("$cur_property not handled for property getParameter");
	}

}
push @vstxsynth_cpp_generated, $space4."}";
push @vstxsynth_cpp_generated, $space4."return value;";
push @vstxsynth_cpp_generated, "}";

open (MYFILE, ">$vstxsynth_cpp");
print MYFILE @vstxsynth_cpp_header;
foreach my $line (@vstxsynth_cpp_generated) {
	print MYFILE $line."\n";
}
print MYFILE @vstxsynth_cpp_footer;
close MYFILE;

############################################### View Controller Swift

open (MYFILE, $viewcontroller_swift);
$header_done = false;
$generated_section = false;
my @viewcontroller_swift_header = ();
my @viewcontroller_swift_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @viewcontroller_swift_header, $line;
	}
	elsif (!$generated_section) {
		push @viewcontroller_swift_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @viewcontroller_swift_generated = ();

# Patch save values
push @viewcontroller_swift_generated, $space4."public func calculatePatchValueString(identifier: String) -> String {";
push @viewcontroller_swift_generated, $space4.'    let value: Float = getParameterValue(identifier: identifier)';
push @viewcontroller_swift_generated, $space4.'    var result: String = ""';
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @viewcontroller_swift_generated, $space4."    if identifier == \"$cur_property\" {";
	if (@{$properties{$cur_property}{ui_selector}} or $properties{$cur_property}{type} eq "boolean" or $properties{$cur_property}{c_type} eq "int") {
		if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @viewcontroller_swift_generated, $space12."result = \"\\(Int(value*$range + 0.5))\"";
       }
		else {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @viewcontroller_swift_generated, $space12."result = \"\\(Int(value*($num_choices-1) + 0.5))\"";
		}
	}
	elsif ($properties{$cur_property}{gui_to_data}) {
		#my $gui_to_data = $properties{$cur_property}{gui_to_data};
		#$gui_to_data =~ s/math\.//g;
		#my $value = "param.value";
		#$gui_to_data =~ s/gui_value/$value/;
		#push @viewcontroller_swift_generated, $space12."result = \"\\($gui_to_data)\"";
		push @viewcontroller_swift_generated, $space12."result = \"\\(value)\""
	}
	elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		push @viewcontroller_swift_generated, $space12."result = \"\\(value)\""
	}
	else {
		error("$cur_property not handled for patch value calculation");
	}
	push @viewcontroller_swift_generated, $space4."    }";
}
push @viewcontroller_swift_generated, $space4."    return result";
push @viewcontroller_swift_generated, $space4."}";
push @viewcontroller_swift_generated, $space4."";

# Property names
push @viewcontroller_swift_generated, $space4."public func getParameterName(index: Int) -> String {";
my $index = 0;
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @viewcontroller_swift_generated, $space4."    if index == $index { return \"$cur_property\" }";
	$index++;
}
push @viewcontroller_swift_generated, $space4.'    return ""';
push @viewcontroller_swift_generated, $space4."}";
push @viewcontroller_swift_generated, "";

# Property values
push @viewcontroller_swift_generated, $space4."public func getParameterValue(identifier: String) -> Float {";
$index = 0;
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @viewcontroller_swift_generated, $space4."    if identifier == \"$cur_property\" { return bridge!.getParameterToGUI(fromDSP:$index) }";
	$index++;
}
push @viewcontroller_swift_generated, $space4.'    return 0';
push @viewcontroller_swift_generated, $space4."}";
push @viewcontroller_swift_generated, "";

# Patch parser
push @viewcontroller_swift_generated, $space4."public func parser(_ parser: XMLParser, foundCharacters string: String) {";
push @viewcontroller_swift_generated, $space8."if (deviceProductID != \"com.blamsoft.Viking\") {";
push @viewcontroller_swift_generated, $space8."    return";
push @viewcontroller_swift_generated, $space8."}";
push @viewcontroller_swift_generated, $space8."var trimmedString = string.trimmingCharacters(in: .whitespacesAndNewlines)";
push @viewcontroller_swift_generated, $space8.'if (curProperty != "" && trimmedString != "") {';
push @viewcontroller_swift_generated, $space12.'if (trimmedString == "true") {';
push @viewcontroller_swift_generated, $space12.'    trimmedString = "1"';
push @viewcontroller_swift_generated, $space12.'}';
push @viewcontroller_swift_generated, $space12.'else if (trimmedString == "false") {';
push @viewcontroller_swift_generated, $space12.'    trimmedString = "0"';
push @viewcontroller_swift_generated, $space12.'}';
push @viewcontroller_swift_generated, $space12.'var value = Float(trimmedString)';
push @viewcontroller_swift_generated, $space12.'if value == nil {';
push @viewcontroller_swift_generated, $space12."    NSLog(\"BlamVST: \\(curProperty) is nil with value \\(trimmedString)\")";
push @viewcontroller_swift_generated, $space12."    return";
push @viewcontroller_swift_generated, $space12.'}';
push @viewcontroller_swift_generated, '';
my $code = <<"END_CODE";
    		// env_mod is not set in some patches
	    	if (curProperty == "env_mod") {
		    	envModFound = true;
            }
		    // Removed items from RE
		    if (curProperty == "mw_source") {
    			if (value! > 4) {
    				value! -= 1;
                }     
            }
    		if (curProperty == "on_source") {
    			if (value! > 4) {
    				value! -= 1;
                }
            }
	    	if (curProperty == "mw_pgm_dest") {
	    		if (value! > 4) {
	    			value! -= 1;
                } 
            }
	    	if (curProperty == "on_pgm_dest") {
	    		if (value! > 4) {
				   value! -= 1;
                } 
            }
		    if (curProperty == "mw_pgm_shaping") {
		    	if (value! > 20) {
		    		value! -= 1;
                }
		    	if (value! > 6) {
		    		value! -= 2;
                }
            }
	    	if (curProperty == "on_pgm_shaping") {
		    	if (value! > 20) {
		    		value! -= 1;
                }
		    	if (value! > 6) {
		    		value! -= 2;
                }
            }
END_CODE
push @viewcontroller_swift_generated, $code;
push @viewcontroller_swift_generated, $space12."// Set the parameter values";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @viewcontroller_swift_generated, $space12."if (curProperty == \"$cur_property\") {";
	my $uppercase_name = uc $cur_property;
	if ($properties{$cur_property}{data_to_gui}) {
		#my $data_to_gui = $properties{$cur_property}{data_to_gui};
		#$data_to_gui =~ s/math\.//x;
		#my $default = $properties{$cur_property}{default};
		#my $replacement = "value!";
		#$data_to_gui =~ s/data_value/$replacement/;
		#push @viewcontroller_swift_generated, $space16."//NSLog(\"BlamVST: $cur_property: \\($data_to_gui)\")";
		#push @viewcontroller_swift_generated, $space16."$cur_property\_parameter?.setValue($data_to_gui, originator: parameterObserverToken!)";
		push @viewcontroller_swift_generated, $space16."bridge!.setParameterToDSPFromGUI($uppercase_name, value: value!)";
		push @viewcontroller_swift_generated, $space16."bridge!.$cur_property = value!";
	}
	elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		if ($properties{$cur_property}{c_type} eq "int") {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @viewcontroller_swift_generated, $space16."bridge!.setParameterToDSPFromGUI($uppercase_name, value: (value! - $properties{$cur_property}{min})/$range)";
			push @viewcontroller_swift_generated, $space16."bridge!.$cur_property = (value! - $properties{$cur_property}{min})/$range";
		}
		else {
			push @viewcontroller_swift_generated, $space16."bridge!.setParameterToDSPFromGUI($uppercase_name, value: value!)";
			push @viewcontroller_swift_generated, $space16."bridge!.$cur_property = value!";
		}
	}
	elsif (@{$properties{$cur_property}{ui_selector}}) {
		my $num_choices = @{$properties{$cur_property}{ui_selector}};
		push @viewcontroller_swift_generated, $space16."bridge!.setParameterToDSPFromGUI($uppercase_name, value: value!/($num_choices-1))";
		push @viewcontroller_swift_generated, $space16."bridge!.$cur_property = value!/($num_choices-1)";
	}
	elsif ($properties{$cur_property}{type} eq "boolean") {
		push @viewcontroller_swift_generated, $space16."bridge!.setParameterToDSPFromGUI($uppercase_name, value: value! > 0.5)";
		push @viewcontroller_swift_generated, $space16."bridge!.$cur_property = value! > 0.5";
	}
	else {
		push @viewcontroller_swift_generated, $space16."bridge!.setParameterToDSPFromGUI($uppercase_name, value: value!)";
		push @viewcontroller_swift_generated, $space16."bridge!.$cur_property = value!";
	}
	push @viewcontroller_swift_generated, $space12."}";
}
push @viewcontroller_swift_generated, $space8."}";
push @viewcontroller_swift_generated, $space4."}";
push @viewcontroller_swift_generated, "";

# Patch key
#push @viewcontroller_swift_generated, $space4."func calculatePatchKey() -> Float {";
#push @viewcontroller_swift_generated, $space8."var key: Float = 0";
#push @viewcontroller_swift_generated, $space8."// Add the parameter values";
#foreach my $cur_property (@property_keys) {
#	if ($cur_property =~ /builtin_/) {
#		next;
#	}
#	if ($properties{$cur_property}{rt_owner}) {
#		next;
#	}
#	if ($properties{$cur_property}{performance}) {
#		next;
#	}
#	push @viewcontroller_swift_generated, $space8."key += bridge!.$cur_property";
#}
#push @viewcontroller_swift_generated, $space8."return key";
#push @viewcontroller_swift_generated, $space4."}";
#push @viewcontroller_swift_generated, "";

# layout
push @viewcontroller_swift_generated, $space4."\@objc public func initUI() -> Void {";
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "knob") {
		push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.layout()";
	}
	elsif ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "popup") {
		push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.layout()";
	}
}
push @viewcontroller_swift_generated, '';

# set names
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "knob") {
		push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.UIName = \"$properties{$cur_property}{ui_name}\"";
	}
	elsif ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "popup") {
		push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.UIName = \"$properties{$cur_property}{ui_name}\"";
	}
}
push @viewcontroller_swift_generated, '';

# set popup names
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "popup") {
		push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.itemNames = [";
		foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
			push @viewcontroller_swift_generated, $space8.'    "'.$selector_text.'",';
		}
		push @viewcontroller_swift_generated, $space8."]";
	}
}
push @viewcontroller_swift_generated, '';

# set knob defaults
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "knob") {
		if ($properties{$cur_property}{default}) {
			if ($properties{$cur_property}{gui_to_data}) {
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.defaultValue = Float($properties{$cur_property}{default})";
			}
			elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
				# stepped knob or slider with names
				my $num_choices = @{$properties{$cur_property}{ui_selector}};
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.defaultValue = Float($properties{$cur_property}{default})/Float($num_choices - 1)";
			}
			elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
				# stepped knob or slider without names
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.defaultValue = Float($properties{$cur_property}{default})/Float($properties{$cur_property}{max} - $properties{$cur_property}{min})";
			}
			else {
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.defaultValue = Float($properties{$cur_property}{default})";
			}
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "popup") {
		if ($properties{$cur_property}{default}) {
			push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.defaultItem = $properties{$cur_property}{default}";
		}
	}
}
push @viewcontroller_swift_generated, '';

# set knob value
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "knob") {
		if ($properties{$cur_property}{default}) {
			if ($properties{$cur_property}{gui_to_data}) {
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = Float($properties{$cur_property}{default})";
			}
			elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
				# stepped knob or slider with names
				my $num_choices = @{$properties{$cur_property}{ui_selector}};
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = Float($properties{$cur_property}{default})/Float($num_choices - 1)";
			}
			elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
				# stepped knob or slider without names
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = Float($properties{$cur_property}{default})/Float($properties{$cur_property}{max} - $properties{$cur_property}{min})";
			}
			else {
				push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = Float($properties{$cur_property}{default})";
			}
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "popup") {
		if ($properties{$cur_property}{default}) {
			push @viewcontroller_swift_generated, $space8."self.$cur_property\_$properties{$cur_property}{au_ui_type}.selectedItem = $properties{$cur_property}{default}";
		}
	}
}
push @viewcontroller_swift_generated, $space4.'}';
push @viewcontroller_swift_generated, "";

# initParameters
push @viewcontroller_swift_generated, $space4."\@objc public func initParameters() -> Void {";
push @viewcontroller_swift_generated, $space8."addObserver(self, forKeyPath: #keyPath(bridge.currentPresetName), options: [.old, .new], context: nil)";
push @viewcontroller_swift_generated, $space8."addObserver(self, forKeyPath: #keyPath(bridge.gate_led), options: [.old, .new], context: nil)";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @viewcontroller_swift_generated, $space8."addObserver(self, forKeyPath: #keyPath(bridge.$cur_property), options: [.old, .new], context: nil)";
}
push @viewcontroller_swift_generated, "";
push @viewcontroller_swift_generated, $space8."observeValue(forKeyPath: #keyPath(bridge.currentPresetName), of: nil, change: nil, context: nil)";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @viewcontroller_swift_generated, $space8."observeValue(forKeyPath: #keyPath(bridge.$cur_property), of: nil, change: nil, context: nil)";
}
push @viewcontroller_swift_generated, $space4."}";
push @viewcontroller_swift_generated, "";

# deinitParameters
push @viewcontroller_swift_generated, $space4."\@objc public func deinitParameters() -> Void {";
push @viewcontroller_swift_generated, $space8."removeObserver(self, forKeyPath: #keyPath(bridge.currentPresetName))";
push @viewcontroller_swift_generated, $space8."removeObserver(self, forKeyPath: #keyPath(bridge.gate_led))";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	push @viewcontroller_swift_generated, $space8."removeObserver(self, forKeyPath: #keyPath(bridge.$cur_property))";
}
push @viewcontroller_swift_generated, $space4."}";
push @viewcontroller_swift_generated, "";
    
# observeValue
push @viewcontroller_swift_generated, $space4."override public func observeValue(forKeyPath keyPath: String?, of object: Any?, change: [NSKeyValueChangeKey : Any]?, context: UnsafeMutableRawPointer?) {";
push @viewcontroller_swift_generated, $space8."DispatchQueue.main.async {";
push @viewcontroller_swift_generated, $space12."if self.bridge == nil { return }";
push @viewcontroller_swift_generated, $space12."if keyPath == #keyPath(bridge.currentPresetName) {";
push @viewcontroller_swift_generated, $space12."    self.patchDisplay.stringValue = self.bridge!.currentPresetName";
push @viewcontroller_swift_generated, $space12."}";
push @viewcontroller_swift_generated, $space12."if keyPath == #keyPath(bridge.gate_led) {";
push @viewcontroller_swift_generated, $space12."    self.gate_led_image.isHidden = self.bridge!.gate_led != 10";
push @viewcontroller_swift_generated, $space12."}";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	if ($properties{$cur_property}{au_ui_type}) {
		push @viewcontroller_swift_generated, $space12."if keyPath == #keyPath(bridge.$cur_property) {";
		#push @viewcontroller_swift_generated, $space16."//userInterfaceQueue.async {";
		if ($properties{$cur_property}{value_switch}) {
			my $value_switch_property = $properties{$cur_property}{value_switch};
			foreach my $value_switch_index (@{$properties{$cur_property}{value_switch_indices}}) {
				push @viewcontroller_swift_generated, $space16."if (self.$value_switch_property\_$properties{$value_switch_property}{au_ui_type}.steppedValue == $value_switch_index) {";
				if ($properties{$cur_property}{au_ui_type} eq "none") {
				}
				#elsif ($properties{$cur_property}{gui_to_data}) {
				#	my $gui_to_data = $properties{$cur_property}{gui_to_data};
				#	$gui_to_data =~ s/math\.//g;
				#	$gui_to_data =~ s/gui_value/value/;
				#	push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", value)";
				#	push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = $gui_to_data";
				#}
				elsif ($properties{$cur_property}{data_to_gui}) {
					my $data_to_gui = $properties{$cur_property}{data_to_gui};
					$data_to_gui =~ s/math\.//g;
					$data_to_gui =~ s/data_value/value/;
					push @viewcontroller_swift_generated, $space20."let value = self.bridge!.$cur_property";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $data_to_gui)";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = value";
				}
				elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
					my $num_choices = @{$properties{$cur_property}{ui_selector}};
					push @viewcontroller_swift_generated, $space20."let value = Int(self.bridge!.$cur_property*($num_choices-1) + 0.5)";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_popup.selectedItem = value";
				}
				elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
					# stepped knob or slider with names
					push @viewcontroller_swift_generated, $space20."let names: [String] = [";
					my $num_choices = @{$properties{$cur_property}{ui_selector}};
					foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
						push @viewcontroller_swift_generated, $space20.'    "'.$selector_text.'",';
					}
					push @viewcontroller_swift_generated, $space20."]";
					push @viewcontroller_swift_generated, $space20."let value = Int(self.bridge!.$cur_property*($num_choices-1) + 0.5)";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = names[value]";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.steppedValue = value";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = self.bridge!.$cur_property";
				}
				elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
					# stepped knob or slider without names
					if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
						my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
						push @viewcontroller_swift_generated, $space20."let value = Int(self.bridge!.$cur_property*$range + 0.5) + $properties{$cur_property}{min}";
						push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.steppedValue = Int(self.bridge!.$cur_property*$range + 0.5)";
					}
					else {
						push @viewcontroller_swift_generated, $space20."let value = Int(self.bridge!.$cur_property > 0.5)";
						push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.steppedValue = value";
					}
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%d $properties{$cur_property}{units}\", value)";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = self.bridge!.$cur_property";
				}
				elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
					my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
					push @viewcontroller_swift_generated, $space20."let value = self.bridge!.$cur_property*$range + $properties{$cur_property}{min}";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", value)";
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = self.bridge!.$cur_property";
				}
				if ($properties{$cur_property}{c_type} eq "int") {
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.stepped = true";
				}
				else {
					push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.stepped = false";
				}
				push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.UIName = \"$properties{$cur_property}{ui_name}\"";
				push @viewcontroller_swift_generated, $space20."self.$cur_property\_$properties{$cur_property}{au_ui_type}.setNeedsDisplay()";
				push @viewcontroller_swift_generated, $space16."}";
			}
			#push @viewcontroller_swift_generated, $space16."//}";
			push @viewcontroller_swift_generated, $space12."}";
			next;
		}
		if ($properties{$cur_property}{au_ui_type} eq "none") {
		}
		#elsif ($properties{$cur_property}{gui_to_data}) {
		#	my $gui_to_data = $properties{$cur_property}{gui_to_data};
		#	$gui_to_data =~ s/math\.//g;
		#	$gui_to_data =~ s/gui_value/value/;
		#	push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", value)";
		#	push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = $gui_to_data";
		#}
		elsif ($properties{$cur_property}{data_to_gui}) {
			my $data_to_gui = $properties{$cur_property}{data_to_gui};
			$data_to_gui =~ s/math\.//g;
			$data_to_gui =~ s/data_value/value/;
			push @viewcontroller_swift_generated, $space16."let value = self.bridge!.$cur_property";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $data_to_gui)";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = value";
		}
		elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @viewcontroller_swift_generated, $space16."let value = Int(self.bridge!.$cur_property*($num_choices-1) + 0.5)";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_popup.selectedItem = value";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
			# stepped knob or slider with names
			push @viewcontroller_swift_generated, $space16."let names: [String] = [";
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
				push @viewcontroller_swift_generated, $space16.'    "'.$selector_text.'",';
			}
			push @viewcontroller_swift_generated, $space16."]";
			push @viewcontroller_swift_generated, $space16."let value = Int(self.bridge!.$cur_property*($num_choices-1) + 0.5)";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = names[value]";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.steppedValue = value";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = self.bridge!.$cur_property";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
			# stepped knob or slider without names
			if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
				my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
				push @viewcontroller_swift_generated, $space16."let value = Int(self.bridge!.$cur_property*$range + 0.5) + $properties{$cur_property}{min}";
				push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.steppedValue = Int(self.bridge!.$cur_property*$range + 0.5)";
			}
			else {
				push @viewcontroller_swift_generated, $space16."let value = Int(self.bridge!.$cur_property > 0.5)";
				push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.steppedValue = value";
			}
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%d $properties{$cur_property}{units}\", value)";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = self.bridge!.$cur_property";
		}
		elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @viewcontroller_swift_generated, $space16."let value = self.bridge!.$cur_property*$range + $properties{$cur_property}{min}";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", value)";
			push @viewcontroller_swift_generated, $space16."self.$cur_property\_$properties{$cur_property}{au_ui_type}.knobValue = self.bridge!.$cur_property";
		}
		else {
			error("$cur_property has au_ui_type $properties{$cur_property}{au_ui_type}\n");
		}
		#push @viewcontroller_swift_generated, $space16."//}";
		push @viewcontroller_swift_generated, $space12.'}';
	}
	else {
		error("$cur_property has no au_ui_type\n");
	}
}

# value_switch triggers update of switched properties
push @viewcontroller_swift_generated, $space12."// value_switches trigger updates";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance}) {
		next;
	}
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{value_switch}) {
		my $value_switch_property = $properties{$cur_property}{value_switch};
		push @viewcontroller_swift_generated, $space12."if keyPath == #keyPath(bridge.$value_switch_property) {";
		push @viewcontroller_swift_generated, $space12."    self.bridge!.$cur_property = self.bridge!.$cur_property";
		push @viewcontroller_swift_generated, $space12."}";
	}
}

#push @viewcontroller_swift_generated, $space4."        self.custom_parameter_observer(address, value: value)";
push @viewcontroller_swift_generated, $space8."}";
push @viewcontroller_swift_generated, $space4.'}';
push @viewcontroller_swift_generated, "";

# knob/slider changed handlers
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	my $uppercase_name = uc $cur_property;
	if ($properties{$cur_property}{performance}) {
		if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
			push @viewcontroller_swift_generated, $space4."\@IBAction func $cur_property\_changed(_ sender: Knob) {";
			push @viewcontroller_swift_generated, $space4."}";
			push @viewcontroller_swift_generated, "";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") {
		push @viewcontroller_swift_generated, $space4."\@IBAction func $cur_property\_changed(_ sender: Knob) {";
		if ($properties{$cur_property}{value_switch}) {
			my $value_switch_property = $properties{$cur_property}{value_switch};
			foreach my $value_switch_index (@{$properties{$cur_property}{value_switch_indices}}) {
				push @viewcontroller_swift_generated, $space8."if (self.$value_switch_property\_$properties{$value_switch_property}{au_ui_type}.steppedValue == $value_switch_index) {";
				push @viewcontroller_swift_generated, $space12."if sender.MIDILearn { bridge!.midiLearn($uppercase_name); return }";
				push @viewcontroller_swift_generated, $space12."if sender.MIDIForget { bridge!.midiForget($uppercase_name); return }";
				push @viewcontroller_swift_generated, $space12."if sender.beginEditing { bridge!.beginEditing($uppercase_name) }";
				push @viewcontroller_swift_generated, $space12."if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.$cur_property)) }";
				#if ($properties{$cur_property}{data_to_gui}) {
				#	my $data_to_gui = $properties{$cur_property}{data_to_gui};
				#	$data_to_gui =~ s/math\.//g;
				#	$data_to_gui =~ s/data_value/sender.knobValue/;
				#	push @viewcontroller_swift_generated, $space12."if verified {$cur_property\_parameter?.setValue($data_to_gui, originator: parameterObserverToken!)}";
				#	push @viewcontroller_swift_generated, $space12."if verified {sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $cur_property\_parameter!.value)}";
				#	push @viewcontroller_swift_generated, $space12."if (sender.displayText == String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", -0.0)) {";
				#	push @viewcontroller_swift_generated, $space12."    sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", 0.0)";
				#	push @viewcontroller_swift_generated, $space12."}";
				#}
				if ($properties{$cur_property}{data_to_gui}) {
					my $data_to_gui = $properties{$cur_property}{data_to_gui};
					$data_to_gui =~ s/math\.//g;
					$data_to_gui =~ s/data_value/sender.knobValue!/;
					push @viewcontroller_swift_generated, $space12."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
					push @viewcontroller_swift_generated, $space12."bridge!.$cur_property = sender.knobValue!";
					push @viewcontroller_swift_generated, $space12."sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $data_to_gui)";
					push @viewcontroller_swift_generated, $space12."if (sender.displayText == String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", -0.0)) {";
					push @viewcontroller_swift_generated, $space12."    sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", 0.0)";
					push @viewcontroller_swift_generated, $space12."}";
				}
				elsif ($properties{$cur_property}{max} and $properties{$cur_property}{c_type} eq "int") {
					if ($properties{$cur_property}{min}) {
						push @viewcontroller_swift_generated, $space12."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
						push @viewcontroller_swift_generated, $space12."bridge!.$cur_property = sender.knobValue!";
						push @viewcontroller_swift_generated, $space12."sender.displayText = String(format: \"%d $properties{$cur_property}{units}\", $properties{$cur_property}{min} + sender.steppedValue!)";
					}
					else {
						push @viewcontroller_swift_generated, $space12."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
						push @viewcontroller_swift_generated, $space12."bridge!.$cur_property = sender.knobValue!";
						push @viewcontroller_swift_generated, $space12."sender.displayText = String(format: \"%d $properties{$cur_property}{units}\", sender.steppedValue!)";
					}
				}
				elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
					my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
					push @viewcontroller_swift_generated, $space12."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
					push @viewcontroller_swift_generated, $space12."bridge!.$cur_property = sender.knobValue!";
					push @viewcontroller_swift_generated, $space12."sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", sender.knobValue!*$range + $properties{$cur_property}{min})";
					push @viewcontroller_swift_generated, $space12."if (sender.displayText == String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", -0.0)) {";
					push @viewcontroller_swift_generated, $space12."    sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", 0.0)";
					push @viewcontroller_swift_generated, $space12."}";
				}
				elsif (@{$properties{$cur_property}{ui_selector}}) {
					my $num_choices = @{$properties{$cur_property}{ui_selector}};
					push @viewcontroller_swift_generated, $space12."bridge!.setParameterToDSPFromGUI($uppercase_name, value: Float(sender.steppedValue!)/($num_choices-1))";
					push @viewcontroller_swift_generated, $space12."bridge!.$cur_property = Float(sender.steppedValue!)/($num_choices-1)";
					push @viewcontroller_swift_generated, $space12."let names: [String] = [";
					foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
						push @viewcontroller_swift_generated, $space12.'    "'.$selector_text.'",';
					}
					push @viewcontroller_swift_generated, $space12."]";
					push @viewcontroller_swift_generated, $space12."sender.displayText = names[sender.steppedValue!]";
				}			
				push @viewcontroller_swift_generated, $space12."if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.$cur_property), options: [.old, .new], context: nil) }";
				push @viewcontroller_swift_generated, $space12."if sender.endEditing { bridge!.endEditing($uppercase_name) }";
				push @viewcontroller_swift_generated, $space8."}";
			}
			push @viewcontroller_swift_generated, $space4."}";
			push @viewcontroller_swift_generated, $space4."";
			next;	
		}
		push @viewcontroller_swift_generated, $space8."if sender.MIDILearn { bridge!.midiLearn($uppercase_name); return }";
		push @viewcontroller_swift_generated, $space8."if sender.MIDIForget { bridge!.midiForget($uppercase_name); return }";
		push @viewcontroller_swift_generated, $space8."if sender.beginEditing { bridge!.beginEditing($uppercase_name) }";
		push @viewcontroller_swift_generated, $space8."if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.$cur_property)) }";
		#if ($properties{$cur_property}{data_to_gui}) {
		#	my $data_to_gui = $properties{$cur_property}{data_to_gui};
		#	$data_to_gui =~ s/math\.//g;
		#	$data_to_gui =~ s/data_value/sender.knobValue/;
		#	push @viewcontroller_swift_generated, $space8."if verified {$cur_property\_parameter?.setValue($data_to_gui, originator: parameterObserverToken!)}";
		#	push @viewcontroller_swift_generated, $space8."if verified {sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $cur_property\_parameter!.value)}";
		#	push @viewcontroller_swift_generated, $space8."if (sender.displayText == String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", -0.0)) {";
		#	push @viewcontroller_swift_generated, $space8."    sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", 0.0)";
		#	push @viewcontroller_swift_generated, $space8."}";
		#}
		if ($properties{$cur_property}{data_to_gui}) {
			my $data_to_gui = $properties{$cur_property}{data_to_gui};
			$data_to_gui =~ s/math\.//g;
			$data_to_gui =~ s/data_value/sender.knobValue!/;
			push @viewcontroller_swift_generated, $space8."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
			push @viewcontroller_swift_generated, $space8."bridge!.$cur_property = sender.knobValue!";
			push @viewcontroller_swift_generated, $space8."sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $data_to_gui)";
			push @viewcontroller_swift_generated, $space8."if (sender.displayText == String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", -0.0)) {";
			push @viewcontroller_swift_generated, $space8."    sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", 0.0)";
			push @viewcontroller_swift_generated, $space8."}";
		}
		elsif ($properties{$cur_property}{max} and $properties{$cur_property}{c_type} eq "int") {
			if ($properties{$cur_property}{min}) {
				push @viewcontroller_swift_generated, $space8."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
				push @viewcontroller_swift_generated, $space8."bridge!.$cur_property = sender.knobValue!";
				push @viewcontroller_swift_generated, $space8."sender.displayText = String(format: \"%d $properties{$cur_property}{units}\", $properties{$cur_property}{min} + sender.steppedValue!)";
			}
			else {
				push @viewcontroller_swift_generated, $space8."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
				push @viewcontroller_swift_generated, $space8."bridge!.$cur_property = sender.knobValue!";
				push @viewcontroller_swift_generated, $space8."sender.displayText = String(format: \"%d $properties{$cur_property}{units}\", sender.steppedValue!)";
			}
		}
		elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @viewcontroller_swift_generated, $space8."bridge!.setParameterToDSPFromGUI($uppercase_name, value: sender.knobValue!)";
			push @viewcontroller_swift_generated, $space8."bridge!.$cur_property = sender.knobValue!";
			push @viewcontroller_swift_generated, $space8."sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", sender.knobValue!*$range + $properties{$cur_property}{min})";
			push @viewcontroller_swift_generated, $space8."if (sender.displayText == String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", -0.0)) {";
			push @viewcontroller_swift_generated, $space8."    sender.displayText = String(format: \"%.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", 0.0)";
			push @viewcontroller_swift_generated, $space8."}";
		}
		elsif (@{$properties{$cur_property}{ui_selector}}) {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @viewcontroller_swift_generated, $space8."bridge!.setParameterToDSPFromGUI($uppercase_name, value: Float(sender.steppedValue!)/($num_choices-1))";
			push @viewcontroller_swift_generated, $space8."bridge!.$cur_property = Float(sender.steppedValue!)/($num_choices-1)";
			push @viewcontroller_swift_generated, $space8."let names: [String] = [";
			foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
				push @viewcontroller_swift_generated, $space8.'    "'.$selector_text.'",';
			}
			push @viewcontroller_swift_generated, $space8."]";
			push @viewcontroller_swift_generated, $space8."sender.displayText = names[sender.steppedValue!]";
		}
		push @viewcontroller_swift_generated, $space8."if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.$cur_property), options: [.old, .new], context: nil) }";
		push @viewcontroller_swift_generated, $space8."if sender.endEditing { bridge!.endEditing($uppercase_name) }";
		push @viewcontroller_swift_generated, $space4."}";
		push @viewcontroller_swift_generated, "";

		if ($value_switches{$cur_property}) {
			push @viewcontroller_swift_generated, $space4."\@IBAction func $cur_property\_switched_value_changed(_ sender: Knob) {";
			push @viewcontroller_swift_generated, $space8."if sender.beginEditing { bridge!.beginEditing($uppercase_name) }";
			push @viewcontroller_swift_generated, $space8."if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.$cur_property)) }";
			foreach my $sub_cur_property (@property_keys) {
				if ($properties{$sub_cur_property}{value_switch} and $properties{$sub_cur_property}{value_switch} eq $cur_property) {
					push @viewcontroller_swift_generated, $space8."$sub_cur_property\_changed(sender)";
				}
			}
			push @viewcontroller_swift_generated, $space8."if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.$cur_property), options: [.old, .new], context: nil) }";
			push @viewcontroller_swift_generated, $space8."if sender.endEditing { bridge!.endEditing($uppercase_name) }";
			push @viewcontroller_swift_generated, $space4."}";
			push @viewcontroller_swift_generated, $space4."";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @viewcontroller_swift_generated, $space4."\@IBAction func $cur_property\_changed(_ sender: Popup) {";
		push @viewcontroller_swift_generated, $space8."if sender.MIDILearn { bridge!.midiLearn($uppercase_name); return }";
		push @viewcontroller_swift_generated, $space8."if sender.MIDIForget { bridge!.midiForget($uppercase_name); return }";
		push @viewcontroller_swift_generated, $space8."if sender.beginEditing { bridge!.beginEditing($uppercase_name) }";
		push @viewcontroller_swift_generated, $space8."if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.$cur_property)) }";
		my $num_choices = @{$properties{$cur_property}{ui_selector}};
		push @viewcontroller_swift_generated, $space8."bridge!.setParameterToDSPFromGUI($uppercase_name, value: Float(sender.selectedItem)/($num_choices-1))";
		push @viewcontroller_swift_generated, $space8."bridge!.$cur_property = Float(sender.selectedItem)/($num_choices-1)";
		push @viewcontroller_swift_generated, $space8."if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.$cur_property), options: [.old, .new], context: nil) }";
		push @viewcontroller_swift_generated, $space8."if sender.endEditing { bridge!.endEditing($uppercase_name) }";
		push @viewcontroller_swift_generated, $space4."}";
		push @viewcontroller_swift_generated, $space4."";
	}
}

# UI variables
push @viewcontroller_swift_generated, $space4."// UI Elements";
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{performance} and !$properties{$cur_property}{max} and !$properties{$cur_property}{min}) {
		next;
	}
	if ($properties{$cur_property}{au_ui_type}) {
		if ($properties{$cur_property}{au_ui_type} eq "slider") {
			push @viewcontroller_swift_generated, $space4."\@IBOutlet weak var $cur_property\_slider: Knob!";	
		}
		elsif ($properties{$cur_property}{au_ui_type} eq "knob") {
			push @viewcontroller_swift_generated, $space4."\@IBOutlet weak var $cur_property\_knob: Knob!";
		}
		elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
			push @viewcontroller_swift_generated, $space4."\@IBOutlet weak var $cur_property\_popup: Popup!";
		}
		elsif ($properties{$cur_property}{au_ui_type} eq "button") {
			#push @viewcontroller_swift_generated, $space4."\@IBOutlet weak var $cur_property\_button: Button!";
		}
		elsif ($properties{$cur_property}{au_ui_type} eq "none") {
			next;
		}
		else {
			error("$cur_property has au_ui_type $properties{$cur_property}{au_ui_type}\n");
		}
	}
	else {
		error("$cur_property has no au_ui_type\n");
	}
}
push @viewcontroller_swift_generated, "";

open (MYFILE, ">$viewcontroller_swift");
print MYFILE @viewcontroller_swift_header;
foreach my $line (@viewcontroller_swift_generated) {
	print MYFILE $line."\n";
}
print MYFILE @viewcontroller_swift_footer;
close MYFILE;
