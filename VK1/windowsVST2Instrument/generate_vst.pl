# Copyright 2016 Blamsoft, Inc.

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;

my $hdgui_lua = "./hdgui.lua";
my $vstxsynth_cpp = "./VK-1 Viking Synthesizer/vstxsynth.cpp";
my $editor_h = "./VK-1 Viking Synthesizer/editor.h";
my $editor_cpp = "./VK-1 Viking Synthesizer/editor.cpp";
my $load_repatch_cpp = "./VK-1 Viking Synthesizer/load_repatch.cpp";
my $save_repatch_cpp = "./VK-1 Viking Synthesizer/save_repatch.cpp";
my $resource_h = "./resource.h";
my $parameters_h = "./VK-1 Viking Synthesizer/parameters.h";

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
my $cur_zero_snap = false;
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
			if ($1 eq "zero_snap_knob" ) {
				$cur_zero_snap = true;
			}
			else {
				$cur_zero_snap = false;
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
				$properties{$cur_property}{zero_snap} = $cur_zero_snap;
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
				$properties{$cur_property}{zero_snap} = $cur_zero_snap;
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

############################################### load_repatch

open (MYFILE, $load_repatch_cpp);
my $header_done = false;
my $generated_section = false;
my @load_repatch_cpp_header = ();
my @load_repatch_cpp_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @load_repatch_cpp_header, $line;
	}
	elsif (!$generated_section) {
		push @load_repatch_cpp_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @load_repatch_cpp_generated = ();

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
	push @load_repatch_cpp_generated, $space12."if (wcscmp(propertyName, L\"$cur_property\") == 0) {";
	my $uppercase_name = uc $cur_property;
	if ($properties{$cur_property}{c_type} and $properties{$cur_property}{c_type} eq "int") {
		if ($properties{$cur_property}{max} or $properties{$cur_property}{min}) {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @load_repatch_cpp_generated, $space16."setParameter($uppercase_name, (value - $properties{$cur_property}{min})/$range);";
		}
		elsif (@{$properties{$cur_property}{ui_selector}}) {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @load_repatch_cpp_generated, $space16."setParameter($uppercase_name, value/($num_choices-1));";
		}
	}
	else {
		push @load_repatch_cpp_generated, $space16."setParameter($uppercase_name, value);";
	}
	push @load_repatch_cpp_generated, $space12."}";
}

open (MYFILE, ">$load_repatch_cpp");
print MYFILE @load_repatch_cpp_header;
foreach my $line (@load_repatch_cpp_generated) {
	print MYFILE $line."\n";
}
print MYFILE @load_repatch_cpp_footer;
close MYFILE;

############################################### save_repatch

open (MYFILE, $save_repatch_cpp);
$header_done = false;
$generated_section = false;
my @save_repatch_cpp_header = ();
my @save_repatch_cpp_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @save_repatch_cpp_header, $line;
	}
	elsif (!$generated_section) {
		push @save_repatch_cpp_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @save_repatch_cpp_generated = ();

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
	if ($cur_property eq "pitch_bend" or $cur_property eq "mod_wheel") {
		next;
	}
	if ($cur_property eq "osc2_freq_semitones" or $cur_property eq "osc3_freq_semitones") {
		next;
	}
	if ($cur_property eq "glide_on") {
		next;
	}
	if ($cur_property eq "resonance_compensation") {
		next;
	}
	push @save_repatch_cpp_generated, $space4."// $cur_property";
	push @save_repatch_cpp_generated, $space4."if (FAILED(hr = pWriter->WriteStartElement(NULL, L\"Value\", NULL))) goto Failure;";
	push @save_repatch_cpp_generated, $space4."if (FAILED(hr = pWriter->WriteAttributeString(NULL, L\"property\", NULL, L\"$cur_property\"))) goto Failure;";
	if ($cur_property eq "osc2_freq_sensitivity" or $cur_property eq "osc3_freq_sensitivity" or $cur_property eq "release_on") {
		push @save_repatch_cpp_generated, $space4."if (FAILED(hr = pWriter->WriteAttributeString(NULL, L\"type\", NULL, L\"boolean\"))) goto Failure;";
	}
	else {
		push @save_repatch_cpp_generated, $space4."if (FAILED(hr = pWriter->WriteAttributeString(NULL, L\"type\", NULL, L\"number\"))) goto Failure;";
	}
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		if ($properties{$cur_property}{c_type} eq "int") {
			if ($cur_property eq "osc2_freq_sensitivity" or $cur_property eq "osc3_freq_sensitivity" or $cur_property eq "release_on") {
				push @save_repatch_cpp_generated, $space4."if ($cur_property\_knob->steppedValue == 1) {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"true\");";
				push @save_repatch_cpp_generated, $space4."}";
				push @save_repatch_cpp_generated, $space4."else {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"false\");";
				push @save_repatch_cpp_generated, $space4."}";
			}
			elsif ($cur_property eq "mw_source" or $cur_property eq "on_source") {
				push @save_repatch_cpp_generated, $space4."if ($cur_property\_knob->steppedValue > 3) {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%d\", $cur_property\_knob->steppedValue + 1);";
				push @save_repatch_cpp_generated, $space4."}";
				push @save_repatch_cpp_generated, $space4."else {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%d\", $cur_property\_knob->steppedValue);";
				push @save_repatch_cpp_generated, $space4."}";
			}
			else {
				push @save_repatch_cpp_generated, $space4."swprintf(propertyValue, 100, L\"\%d\", $cur_property\_knob->steppedValue);";
			}
		}
		else {
			if ($cur_property eq "glide") {
				push @save_repatch_cpp_generated, $space4."if ((VstXSynth*)effect)->getParameter(GLIDE_ON) == 0.0) {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%f\", 0.0);";
				push @save_repatch_cpp_generated, $space4."}";
				push @save_repatch_cpp_generated, $space4."else {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%f\", $cur_property\_knob->knobValue);";
				push @save_repatch_cpp_generated, $space4."}";
			}
			elsif ($cur_property eq "osc2_freq_normal") {
				push @save_repatch_cpp_generated, $space4."if (osc2_freq_sensitivity_knob->steppedValue == 2) {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%f\", (float)osc2_freq_semitones_knob->steppedValue/14);";
				push @save_repatch_cpp_generated, $space4."}";
				push @save_repatch_cpp_generated, $space4."else {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%f\", $cur_property\_knob->knobValue);";
				push @save_repatch_cpp_generated, $space4."}";
			}
			elsif ($cur_property eq "osc3_freq_normal") {
				push @save_repatch_cpp_generated, $space4."if (osc3_freq_sensitivity_knob->steppedValue == 2) {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%f\", (float)osc3_freq_semitones_knob->steppedValue/14);";
				push @save_repatch_cpp_generated, $space4."}";
				push @save_repatch_cpp_generated, $space4."else {";
				push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%f\", $cur_property\_knob->knobValue);";
				push @save_repatch_cpp_generated, $space4."}";
			}
			else {
				push @save_repatch_cpp_generated, $space4."swprintf(propertyValue, 100, L\"\%f\", $cur_property\_knob->knobValue);";
			}
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		if ($cur_property eq "mw_pgm_dest" or $cur_property eq "on_pgm_dest") {
			push @save_repatch_cpp_generated, $space4."if ($cur_property\_popup->selectedItem > 3) {";
			push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%d\", $cur_property\_popup->selectedItem + 1);";
			push @save_repatch_cpp_generated, $space4."}";
			push @save_repatch_cpp_generated, $space4."else {";
			push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%d\", $cur_property\_popup->selectedItem);";
			push @save_repatch_cpp_generated, $space4."}";
		}
		elsif ($cur_property eq "mw_pgm_shaping" or $cur_property eq "on_pgm_shaping") {
			push @save_repatch_cpp_generated, $space4."if ($cur_property\_popup->selectedItem > 17) {";
			push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%d\", $cur_property\_popup->selectedItem + 3);";
			push @save_repatch_cpp_generated, $space4."}";
			push @save_repatch_cpp_generated, $space4."else if ($cur_property\_popup->selectedItem > 4) {";
			push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%d\", $cur_property\_popup->selectedItem + 2);";
			push @save_repatch_cpp_generated, $space4."}";
			push @save_repatch_cpp_generated, $space4."else {";
			push @save_repatch_cpp_generated, $space4."    swprintf(propertyValue, 100, L\"\%d\", $cur_property\_popup->selectedItem);";
			push @save_repatch_cpp_generated, $space4."}";
		}
		else {
			push @save_repatch_cpp_generated, $space4."swprintf(propertyValue, 100, L\"\%d\", $cur_property\_popup->selectedItem);";
		}
	}
	else {
		my $uppercase_name = uc $cur_property;
		if ($properties{$cur_property}{c_type} eq "int") {
			if ($properties{$cur_property}{max} or $properties{$cur_property}{min}) {
				my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
				push @save_repatch_cpp_generated, $space4."swprintf(propertyValue, 100, L\"\%d\", (int)($range*((VstXSynth*)effect)->getParameter($uppercase_name) + 0.5f));";
			}
		}
		else {
			push @save_repatch_cpp_generated, $space4."swprintf(propertyValue, 100, L\"\%f\", ((VstXSynth*)effect)->getParameter($uppercase_name));";
		}
	}
	push @save_repatch_cpp_generated, $space4."if (FAILED(hr = pWriter->WriteString(propertyValue))) goto Failure;";
	push @save_repatch_cpp_generated, $space4."if (FAILED(hr = pWriter->WriteFullEndElement())) goto Failure;";
	push @save_repatch_cpp_generated, "";
}

open (MYFILE, ">$save_repatch_cpp");
print MYFILE @save_repatch_cpp_header;
foreach my $line (@save_repatch_cpp_generated) {
	print MYFILE $line."\n";
}
print MYFILE @save_repatch_cpp_footer;
close MYFILE;

############################################### Resource h

open (MYFILE, $resource_h);
$header_done = false;
$generated_section = false;
my @resource_h_header = ();
my @resource_h_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @resource_h_header, $line;
	}
	elsif (!$generated_section) {
		push @resource_h_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @resource_h_generated = ();

push @resource_h_generated, "#define PANEL 1";
push @resource_h_generated, "#define UP_ARROW 2";
push @resource_h_generated, "#define DOWN_ARROW 3";
push @resource_h_generated, "#define OPEN_PATCH 4";
push @resource_h_generated, "#define SAVE_PATCH 5";
push @resource_h_generated, "#define GATE_LED 6";
my $resource_num = 7;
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		my $uppercase_name = uc $cur_property;
		push @resource_h_generated, "#define $uppercase_name\_FILMSTRIP $resource_num";
		$resource_num++;
	}
}
push @resource_h_generated, "";

push @resource_h_generated, "#define PANEL_RESOURCE \"#1\"";
push @resource_h_generated, "#define UP_ARROW_RESOURCE \"#2\"";
push @resource_h_generated, "#define DOWN_ARROW_RESOURCE \"#3\"";
push @resource_h_generated, "#define OPEN_PATCH_RESOURCE \"#4\"";
push @resource_h_generated, "#define SAVE_PATCH_RESOURCE \"#5\"";
push @resource_h_generated, "#define GATE_LED_RESOURCE \"#6\"";
$resource_num = 7;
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		my $uppercase_name = uc $cur_property;
		push @resource_h_generated, "#define $uppercase_name\_RESOURCE \"#$resource_num\"";
		$resource_num++;
	}
}

open (MYFILE, ">$resource_h");
print MYFILE @resource_h_header;
foreach my $line (@resource_h_generated) {
	print MYFILE $line."\n";
}
print MYFILE @resource_h_footer;
close MYFILE;

############################################### Editor h

open (MYFILE, $editor_h);
$header_done = false;
$generated_section = false;
my @editor_h_header = ();
my @editor_h_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @editor_h_header, $line;
	}
	elsif (!$generated_section) {
		push @editor_h_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @editor_h_generated = ();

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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		push @editor_h_generated, "    class knob_t *$cur_property\_knob;";
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_h_generated, "    class popup_t *$cur_property\_popup;";
	}
}

open (MYFILE, ">$editor_h");
print MYFILE @editor_h_header;
foreach my $line (@editor_h_generated) {
	print MYFILE $line."\n";
}
print MYFILE @editor_h_footer;
close MYFILE;

############################################### Editor cpp

open (MYFILE, $editor_cpp);
$header_done = false;
$generated_section = false;
my @editor_cpp_header = ();
my @editor_cpp_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @editor_cpp_header, $line;
	}
	elsif (!$generated_section) {
		push @editor_cpp_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @editor_cpp_generated = ();

push @editor_cpp_generated, "void editor_t::getToolTipInfo(int *x, int *y, char *text) {";
for (my $state = 0; $state < 2; $state++) {
	my $state_string = "";
	if ($state == 0) {
		$state_string = "active";
	}
	else {
		$state_string = "hovering";
	}
	push @editor_cpp_generated, "    // $state_string";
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
			if ($properties{$cur_property}{au_ui_type} eq "none") {
				next;
			}
			if ($properties{$cur_property}{au_ui_type} eq "popup" and $state_string eq "hovering") {
				push @editor_cpp_generated, "    if ($cur_property\_popup->$state_string) {";
				my $num_choices = @{$properties{$cur_property}{ui_selector}};
				my $choice = 0;
				foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
					push @editor_cpp_generated, $space8."if ($cur_property\_popup->selectedItem == $choice) {";
					push @editor_cpp_generated, $space8."    sprintf(text, \"$properties{$cur_property}{ui_name}: $selector_text\");";
					push @editor_cpp_generated, $space8."}";
					$choice++;
				}
				push @editor_cpp_generated, $space8."*x = $cur_property\_popup->xLoc;";
				push @editor_cpp_generated, $space8."*y = $cur_property\_popup->yLoc + $cur_property\_popup->height + 20;";
				push @editor_cpp_generated, $space8."return;";
				push @editor_cpp_generated, $space4."}";
				next;
			}
			elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
				next;
			}
			push @editor_cpp_generated, "    if ($cur_property\_knob->$state_string) {";
			if ($properties{$cur_property}{value_switch}) {
				my $value_switch_property = $properties{$cur_property}{value_switch};
				foreach my $value_switch_index (@{$properties{$cur_property}{value_switch_indices}}) {
					push @editor_cpp_generated, $space8."if ($value_switch_property\_knob->steppedValue == $value_switch_index) {";
					if ($properties{$cur_property}{au_ui_type} eq "none") {
					}
					elsif ($properties{$cur_property}{data_to_gui}) {
						my $data_to_gui = $properties{$cur_property}{data_to_gui};
						$data_to_gui =~ s/math\.//g;
						$data_to_gui =~ s/data_value/$cur_property\_knob->knobValue/;
						if ($properties{$cur_property}{units}) {
							push @editor_cpp_generated, $space12."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $data_to_gui);";
						}
						else {
							push @editor_cpp_generated, $space12."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f\", $data_to_gui);";
						}
					}
					elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
						# stepped knob or slider with names
						my $num_choices = @{$properties{$cur_property}{ui_selector}};
						my $choice = 0;
						foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
							push @editor_cpp_generated, $space12."if ($cur_property\_knob->steppedValue == $choice) {";
							push @editor_cpp_generated, $space12."    sprintf(text, \"$properties{$cur_property}{ui_name}: $selector_text\");";
							push @editor_cpp_generated, $space12."}";
							$choice++;
						}
					}
					elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
						if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
							push @editor_cpp_generated, $space12."int value = $cur_property\_knob->steppedValue + $properties{$cur_property}{min};";
							if ($properties{$cur_property}{units}) {
								push @editor_cpp_generated, $space12."sprintf(text, \"$properties{$cur_property}{ui_name}: %d $properties{$cur_property}{units}\", value);";
							}
							else {
								push @editor_cpp_generated, $space12."sprintf(text, \"$properties{$cur_property}{ui_name}: %d\", value);";
							}
						}
						else {
							push @editor_cpp_generated, $space12."sprintf(text, \"$properties{$cur_property}{ui_name}: %d\", $cur_property\_knob->steppedValue);";
						}
					}
					elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
						my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
						push @editor_cpp_generated, $space12."double value = $cur_property\_knob->knobValue*$range + $properties{$cur_property}{min};";
						if ($properties{$cur_property}{units}) {
							push @editor_cpp_generated, $space12."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", value);";
						}
						else {
							push @editor_cpp_generated, $space12."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f\", value);";
						}
					}
					push @editor_cpp_generated, $space8."}";
				}
				push @editor_cpp_generated, "        *x = $cur_property\_knob->xLoc;";
				push @editor_cpp_generated, "        *y = $cur_property\_knob->yLoc + $cur_property\_knob->height + 4;";
				push @editor_cpp_generated, "        return;";
				push @editor_cpp_generated, $space4."}";
				next;
			}
			if ($properties{$cur_property}{au_ui_type} eq "none") {
			}
			elsif ($properties{$cur_property}{data_to_gui}) {
				my $data_to_gui = $properties{$cur_property}{data_to_gui};
				$data_to_gui =~ s/math\.//g;
				$data_to_gui =~ s/data_value/$cur_property\_knob->knobValue/;
				if ($properties{$cur_property}{units}) {
					push @editor_cpp_generated, $space8."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", $data_to_gui);";
				}
				else {
					push @editor_cpp_generated, $space8."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f\", $data_to_gui);";
				}
			}
			elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
				# stepped knob or slider with names
				my $num_choices = @{$properties{$cur_property}{ui_selector}};
				my $choice = 0;
				foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
					push @editor_cpp_generated, $space8."if ($cur_property\_knob->steppedValue == $choice) {";
					push @editor_cpp_generated, $space8."    sprintf(text, \"$properties{$cur_property}{ui_name}: $selector_text\");";
					push @editor_cpp_generated, $space8."}";
					$choice++;
				}
			}
			elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
				# stepped knob or slider without names
				push @editor_cpp_generated, $space8."sprintf(text, \"$properties{$cur_property}{ui_name}: %d\", $cur_property\_knob->steppedValue);";
			}
			elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
				my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
				push @editor_cpp_generated, $space8."double value = $cur_property\_knob->knobValue*$range + $properties{$cur_property}{min};";
				if ($properties{$cur_property}{units}) {
					push @editor_cpp_generated, $space8."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f $properties{$cur_property}{units}\", value);";
				}
				else {
					push @editor_cpp_generated, $space8."sprintf(text, \"$properties{$cur_property}{ui_name}: %.$properties{$cur_property}{decimals}f\", value);";
				}
			}
			push @editor_cpp_generated, "        *x = $cur_property\_knob->xLoc;";
			push @editor_cpp_generated, "        *y = $cur_property\_knob->yLoc + $cur_property\_knob->height + 4;";
			push @editor_cpp_generated, "        return;";
			push @editor_cpp_generated, $space4."}";
		}
		else {
			error("$cur_property has no au_ui_type\n");
		}
	}
}
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::leftMouseDown(void) {";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		if ($properties{$cur_property}{value_switch}) {
			my $value_switch_property = $properties{$cur_property}{value_switch};
			foreach my $value_switch_index (@{$properties{$cur_property}{value_switch_indices}}) {
				push @editor_cpp_generated, $space4."if ($value_switch_property\_knob->steppedValue == $value_switch_index) {";
				push @editor_cpp_generated, $space4."    $cur_property\_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);";
				push @editor_cpp_generated, $space4."}";
			}
		}
		else {
			push @editor_cpp_generated, "    $cur_property\_knob->hitEdit(myMouseDownX, myMouseDownY, myMouseMoveY);";
		}
		push @editor_cpp_generated, "    if ($cur_property\_knob->active) {";
		push @editor_cpp_generated, "        ((VstXSynth*)effect)->beginEdit($uppercase_name);";
		push @editor_cpp_generated, "    }";
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_cpp_generated, "    if ($cur_property\_popup->active) {";
		push @editor_cpp_generated, "        ((VstXSynth*)effect)->endEdit($uppercase_name);";
		push @editor_cpp_generated, "        $cur_property\_popup->active = false;";
		push @editor_cpp_generated, "    }";
		push @editor_cpp_generated, "    $cur_property\_popup->hitEdit(myWindow, myMouseDownX, myMouseDownY);";
		push @editor_cpp_generated, "    if ($cur_property\_popup->active) {";
		push @editor_cpp_generated, "        ((VstXSynth*)effect)->beginEdit($uppercase_name);";
		push @editor_cpp_generated, "    }";
	}
}
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::rightMouseDown(void) {";
push @editor_cpp_generated, "    bool showMenu = false;";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		if ($properties{$cur_property}{value_switch}) {
			my $value_switch_property = $properties{$cur_property}{value_switch};
			foreach my $value_switch_index (@{$properties{$cur_property}{value_switch_indices}}) {
				push @editor_cpp_generated, $space4."if ($value_switch_property\_knob->steppedValue == $value_switch_index) {";
				push @editor_cpp_generated, $space4."    showMenu |= $cur_property\_knob->hitLearn(myMouseDownX, myMouseDownY);";
				push @editor_cpp_generated, $space4."}";
			}
		}
		else {
			push @editor_cpp_generated, "    showMenu |= $cur_property\_knob->hitLearn(myMouseDownX, myMouseDownY);";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_cpp_generated, "    showMenu |= $cur_property\_popup->hitLearn(myMouseDownX, myMouseDownY);";
	}
}
push @editor_cpp_generated, "    if (showMenu) {";
push @editor_cpp_generated, "        popupMIDILearnMenu();";
push @editor_cpp_generated, "    }";
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::mouseUp(void) {";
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
	if ($cur_property eq "pitch_bend") {
		my $uppercase_name = uc $cur_property;
		push @editor_cpp_generated, "    if ($cur_property\_knob->active) {";
		push @editor_cpp_generated, "        $cur_property\_knob->knobValue = 0.5;";
		push @editor_cpp_generated, "        ((VstXSynth*)effect)->setParameterAutomated($uppercase_name, $cur_property\_knob->knobValue);";
		push @editor_cpp_generated, "    }";
	}
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		my $uppercase_name = uc $cur_property;
		push @editor_cpp_generated, "    if ($cur_property\_knob->active) {";
		push @editor_cpp_generated, "        ((VstXSynth*)effect)->endEdit($uppercase_name);";
		push @editor_cpp_generated, "    }";
		push @editor_cpp_generated, "    $cur_property\_knob->active = false;";
	}
}
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::mouseMove(void) {";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		push @editor_cpp_generated, $space4."if ($cur_property\_knob->active) {";
		push @editor_cpp_generated, $space4."    if (GetKeyState(VK_CONTROL) < 0) {";
		my $default = 0;
		if ($properties{$cur_property}{default}) {
			$default = $properties{$cur_property}{default};
		}
		if ($properties{$cur_property}{gui_to_data}) {
			push @editor_cpp_generated, $space12."$cur_property\_knob->knobValue = $default;";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
			# stepped knob or slider with names
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @editor_cpp_generated, $space12."$cur_property\_knob->knobValue = (float)$default/($num_choices - 1);";
			push @editor_cpp_generated, $space12."$cur_property\_knob->steppedValue = $default;";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
			# stepped knob or slider without names
			my $value = $default;
			if ($properties{$cur_property}{min}) {
				$value = $default - $properties{$cur_property}{min};
			}
			push @editor_cpp_generated, $space12."$cur_property\_knob->knobValue = (float)$value/($properties{$cur_property}{max} - $properties{$cur_property}{min});";
			push @editor_cpp_generated, $space12."$cur_property\_knob->steppedValue = $value;";
		}
		else {
			push @editor_cpp_generated, $space12."$cur_property\_knob->knobValue = $default;";
		}
		push @editor_cpp_generated, $space4."    }";
		push @editor_cpp_generated, $space4."    else {";
		push @editor_cpp_generated, $space4."        $cur_property\_knob->move(myMouseMoveY, GetKeyState(VK_SHIFT) < 0);";
		push @editor_cpp_generated, $space4."    }";
		my $uppercase_name = uc $cur_property;
		if ($properties{$cur_property}{gui_to_data}) {
			push @editor_cpp_generated, $space8."((VstXSynth*)effect)->setParameterAutomated($uppercase_name, $cur_property\_knob->knobValue);";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
			# stepped knob or slider with names
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @editor_cpp_generated, $space8."((VstXSynth*)effect)->setParameterAutomated($uppercase_name, (float)$cur_property\_knob->steppedValue/($num_choices - 1));";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
			# stepped knob or slider without names
			push @editor_cpp_generated, $space8."((VstXSynth*)effect)->setParameterAutomated($uppercase_name, (float)$cur_property\_knob->steppedValue/($properties{$cur_property}{max} - $properties{$cur_property}{min}));";
		}
		else {
			push @editor_cpp_generated, $space8."((VstXSynth*)effect)->setParameterAutomated($uppercase_name, $cur_property\_knob->knobValue);";
		}
		push @editor_cpp_generated, $space4."}";
	}
}
push @editor_cpp_generated, "";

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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		push @editor_cpp_generated, $space4."$cur_property\_knob->hovering = false;";
		if ($properties{$cur_property}{value_switch}) {
			my $value_switch_property = $properties{$cur_property}{value_switch};
			foreach my $value_switch_index (@{$properties{$cur_property}{value_switch_indices}}) {
				push @editor_cpp_generated, $space4."if ($value_switch_property\_knob->steppedValue == $value_switch_index) {";
				push @editor_cpp_generated, $space4."    $cur_property\_knob->hover(myMouseHoverX, myMouseHoverY);";
				push @editor_cpp_generated, $space4."}";
			}
		}
		else {
			push @editor_cpp_generated, $space4."$cur_property\_knob->hover(myMouseHoverX, myMouseHoverY);";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_cpp_generated, $space4."$cur_property\_popup->hovering = false;";
		push @editor_cpp_generated, $space4."$cur_property\_popup->hover(myMouseHoverX, myMouseHoverY);";
	}
}
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::menuClicked(int item) {";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		push @editor_cpp_generated, $space4."if ($cur_property\_knob->learning) {";
		my $uppercase_name = uc $cur_property;
		push @editor_cpp_generated, $space4."    if (item == 0) {";
		push @editor_cpp_generated, $space4."        ((VstXSynth*)effect)->MIDILearn($uppercase_name);";
		push @editor_cpp_generated, $space4."    }";
		push @editor_cpp_generated, $space4."    else {";
		push @editor_cpp_generated, $space4."        ((VstXSynth*)effect)->MIDIForget($uppercase_name);";
		push @editor_cpp_generated, $space4."    }";
		push @editor_cpp_generated, $space4."}";
	}
	if ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_cpp_generated, $space4."if ($cur_property\_popup->learning) {";
		my $uppercase_name = uc $cur_property;
		push @editor_cpp_generated, $space4."    if (item == 0) {";
		push @editor_cpp_generated, $space4."        ((VstXSynth*)effect)->MIDILearn($uppercase_name);";
		push @editor_cpp_generated, $space4."    }";
		push @editor_cpp_generated, $space4."    else {";
		push @editor_cpp_generated, $space4."        ((VstXSynth*)effect)->MIDIForget($uppercase_name);";
		push @editor_cpp_generated, $space4."    }";
		push @editor_cpp_generated, $space4."    $cur_property\_popup->learning = false;";
		push @editor_cpp_generated, $space4."}";
	}
}
push @editor_cpp_generated, "";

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
	if ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_cpp_generated, $space4."if ($cur_property\_popup->active) {";
		push @editor_cpp_generated, $space4."    $cur_property\_popup->selectedItem = item;";
		my $num_choices = @{$properties{$cur_property}{ui_selector}};
		my $uppercase_name = uc $cur_property;
		push @editor_cpp_generated, $space4."    ((VstXSynth*)effect)->setParameterAutomated($uppercase_name, (float)$cur_property\_popup->selectedItem/($num_choices - 1));";
		push @editor_cpp_generated, $space4."    ((VstXSynth*)effect)->endEdit($uppercase_name);";
		push @editor_cpp_generated, $space4."    $cur_property\_popup->active = false;";
		push @editor_cpp_generated, $space4."}";
	}
}
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "bool editor_t::controlsAreDirty(void) {";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		push @editor_cpp_generated, "    if ($cur_property\_knob->isDirty()) return true;";
	}
}
push @editor_cpp_generated, "    return false;";
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::paintControls(HWND hWnd, HDC memDC, BLENDFUNCTION bf) {";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		if (@{$properties{$cur_property}{ui_selector}} or $properties{$cur_property}{c_type} eq "int") {
			push @editor_cpp_generated, "    $cur_property\_knob->stepped = true;";
		}
		else {
			push @editor_cpp_generated, "    $cur_property\_knob->stepped = false;";
		}
		if ($properties{$cur_property}{value_switch}) {
			my $value_switch_property = $properties{$cur_property}{value_switch};
			foreach my $value_switch_index (@{$properties{$cur_property}{value_switch_indices}}) {
				push @editor_cpp_generated, $space4."if ($value_switch_property\_knob->steppedValue == $value_switch_index) {";
				push @editor_cpp_generated, $space4."    $cur_property\_knob->overlayControl(hWnd, memDC, bf);";
				push @editor_cpp_generated, $space4."}";
			}
		}
		else {
			push @editor_cpp_generated, "    $cur_property\_knob->overlayControl(hWnd, memDC, bf);";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_cpp_generated, "    $cur_property\_popup->overlayControl(hWnd, memDC);";
	}
}
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::createControls(void) {";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		push @editor_cpp_generated, "    HRSRC $cur_property\_resource = ::FindResource((HINSTANCE)hInstance, $uppercase_name\_RESOURCE, \"PNG\");";
		push @editor_cpp_generated, "    $cur_property\_knob = new knob_t($cur_property\_resource, $uppercase_name\_X, $uppercase_name\_Y, $uppercase_name\_W, $uppercase_name\_H, $uppercase_name\_N);";
		if (@{$properties{$cur_property}{ui_selector}}) {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @editor_cpp_generated, "    $cur_property\_knob->numSteps = $num_choices;";
		}
		elsif ($properties{$cur_property}{c_type} eq "int") {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @editor_cpp_generated, "    $cur_property\_knob->numSteps = $range + 1;";
		}
		if ($properties{$cur_property}{zero_snap}) {
			push @editor_cpp_generated, "    $cur_property\_knob->zeroSnap = true;";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} eq "popup") {
		my $num_choices = @{$properties{$cur_property}{ui_selector}};
		push @editor_cpp_generated, $space4."$cur_property\_popup = new popup_t($uppercase_name\_X, $uppercase_name\_Y, $uppercase_name\_W, $uppercase_name\_H, $num_choices);";
		my $choice_num = 0;
		foreach my $choice_name (@{$properties{$cur_property}{ui_selector}}) {
			push @editor_cpp_generated, $space4."$cur_property\_popup->setMenuItem($choice_num, \"$choice_name\");";
			$choice_num++;
		}
	}
}
# set knob defaults
push @editor_cpp_generated, $space4."// defaults";
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "knob") {
		my $default = 0;
		if ($properties{$cur_property}{default}) {
			$default = $properties{$cur_property}{default};
		}
		if ($properties{$cur_property}{gui_to_data}) {
			push @editor_cpp_generated, $space4."$cur_property\_knob->knobValue = $default;";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
			# stepped knob or slider with names
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @editor_cpp_generated, $space4."$cur_property\_knob->knobValue = (float)$default/($num_choices - 1);";
			push @editor_cpp_generated, $space4."$cur_property\_knob->steppedValue = $default;";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
			# stepped knob or slider without names
			my $value = $default;
			if ($properties{$cur_property}{min}) {
				$value = $default - $properties{$cur_property}{min};
			}
			push @editor_cpp_generated, $space4."$cur_property\_knob->knobValue = (float)$value/($properties{$cur_property}{max} - $properties{$cur_property}{min});";
			push @editor_cpp_generated, $space4."$cur_property\_knob->steppedValue = $value;";
		}
		else {
			push @editor_cpp_generated, $space4."$cur_property\_knob->knobValue = $default;";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "popup") {
		if ($properties{$cur_property}{default}) {
			push @editor_cpp_generated, $space4."$cur_property\_popup->selectedItem = $properties{$cur_property}{default};";
		}
		else {
			push @editor_cpp_generated, $space4."$cur_property\_popup->selectedItem = 0;";
		}
	}
}
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::setParameterToEditorFromDSP(int index, float value) {";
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
	push @editor_cpp_generated, $space4."if (index == $uppercase_name) {";
	if ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "knob") {
		if ($properties{$cur_property}{gui_to_data}) {
			push @editor_cpp_generated, $space8."$cur_property\_knob->knobValue = value;";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and @{$properties{$cur_property}{ui_selector}}) {
			# stepped knob or slider with names
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			push @editor_cpp_generated, $space8."$cur_property\_knob->knobValue = value;";
			push @editor_cpp_generated, $space8."$cur_property\_knob->steppedValue = (int)(value*($num_choices - 1) + 0.5);";
		}
		elsif (($properties{$cur_property}{au_ui_type} eq "knob" or $properties{$cur_property}{au_ui_type} eq "slider") and $properties{$cur_property}{c_type} eq "int") {
			# stepped knob or slider without names
			push @editor_cpp_generated, $space8."$cur_property\_knob->knobValue = value;";
			push @editor_cpp_generated, $space8."$cur_property\_knob->steppedValue = (int)(value*($properties{$cur_property}{max} - $properties{$cur_property}{min}) + 0.5);";
		}
		else {
			push @editor_cpp_generated, $space8."$cur_property\_knob->knobValue = value;";
		}
	}
	elsif ($properties{$cur_property}{au_ui_type} and $properties{$cur_property}{au_ui_type} eq "popup") {
		my $num_choices = @{$properties{$cur_property}{ui_selector}};
		push @editor_cpp_generated, $space8."$cur_property\_popup->selectedItem = (int)(value*($num_choices - 1) + 0.5);";
	}
	push @editor_cpp_generated, $space4."}";
}
push @editor_cpp_generated, $space4.'if (IsWindowVisible(myWindow)) {';
push @editor_cpp_generated, $space4.'    InvalidateRect(myWindow, NULL, true);';
push @editor_cpp_generated, $space4.'}';
push @editor_cpp_generated, "}";
push @editor_cpp_generated, "";

push @editor_cpp_generated, "void editor_t::deleteControls(void) {";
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
	if ($properties{$cur_property}{au_ui_type} eq "knob") {
		push @editor_cpp_generated, "    delete $cur_property\_knob;";
	}
	if ($properties{$cur_property}{au_ui_type} eq "popup") {
		push @editor_cpp_generated, "    delete $cur_property\_popup;";
	}
}
push @editor_cpp_generated, "}";

open (MYFILE, ">$editor_cpp");
print MYFILE @editor_cpp_header;
foreach my $line (@editor_cpp_generated) {
	print MYFILE $line."\n";
}
print MYFILE @editor_cpp_footer;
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

############################################### Bridge h

open (MYFILE, $parameters_h);
$header_done = false;
$generated_section = false;
my @parameters_h_header = ();
my @parameters_h_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @parameters_h_header, $line;
	}
	elsif (!$generated_section) {
		push @parameters_h_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @parameters_h_generated = ();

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
	push @parameters_h_generated, "#define $uppercase_name $property_num";
	$property_num++;
}
push @parameters_h_generated, "";
push @parameters_h_generated, "const int kNumParams = $property_num;";

open (MYFILE, ">$parameters_h");
print MYFILE @parameters_h_header;
foreach my $line (@parameters_h_generated) {
	print MYFILE $line."\n";
}
print MYFILE @parameters_h_footer;
close MYFILE;