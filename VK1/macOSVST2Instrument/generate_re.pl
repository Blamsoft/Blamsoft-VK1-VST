# Copyright 2017 Blamsoft, Inc.

# Enhancement: there could be an objectRef table similar to tag table

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;

my $info_lua = "./info.lua";
my $hdgui_lua = "./hdgui.lua";
my $motherboard_def_lua = "./motherboard_def.lua";
my $realtime_controller_lua = "./realtime_controller.lua";
my $main_cpp = "./main.cpp";
my $properties_h = "./VK-1 Viking Synthesizer/properties.h";
my $outputs_h = "./VK-1 Viking Synthesizer/outputs.h";
my $dsp_cpp = "./VK-1 Viking Synthesizer/dsp.cpp"; 
my $dsp_h = "./VK-1 Viking Synthesizer/dsp.h";
my $fp_type = "float";

my $dir = cwd();
$dir =~ /Blamsoft\/(\w*)\/RackExtension/;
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

# Parse info
my @info = ();
my $device_type;
my $project_name;
open (MYFILE, $info_lua);
while (<MYFILE>) {
	chomp;
	push @info, $_;
}
close MYFILE;

foreach my $line (@info) {
	if ($line =~ /device_type\s*=\s*"(\w+)"/) {
		$device_type = $1;
	}
	if ($line =~ /medium_name\s*=\s*"(\w+)"/) {
		$project_name = $1;
	}
}
unless ($device_type eq "effect" or $device_type eq "instrument" or $device_type eq "utility") {
	error("Error: Could not parse device type\n");
}

# Parse hdgui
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
my $cur_property = "";
my $cur_ui_group = "";
my $cur_audio_input = "";
my $cur_audio_output = "";
my $cur_cv_input = "";
my $cur_cv_output = "";
my %properties = ();
my %ui_groups = ();
my %audio_inputs = ();
my %audio_outputs = ();
my %cv_inputs = ();
my %cv_outputs = ();
my @property_keys = ();
my @ui_group_keys = ();
my @audio_input_keys = ();
my @audio_output_keys = ();
my @cv_input_keys = ();
my @cv_output_keys = ();
my $lcd = false;
my %specified_ccs = ();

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
			push @ui_group_keys, $cur_ui_group;
			@{$ui_groups{$cur_ui_group}} = ();	
		}
		if ($line =~ /-- LCD/) {
			$lcd = true;
		}
	}
	else {
		if ($line =~ /value\s*=\s*"\/custom_properties\/(\w*)"/ and $scope eq 3) {
			$cur_property = $1;
			if ($cur_type =~ /cv_input/) {
				push @{$cv_inputs{$cur_cv_input}{properties}}, $cur_property;
			}
			elsif (!$properties{$cur_property}) {
				push @property_keys, $cur_property;
				push @{$ui_groups{$cur_ui_group}}, $cur_property;
				$properties{$cur_property}{type} = $cur_type;
				$properties{$cur_property}{c_type} = $cur_c_type;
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
				$properties{$cur_property}{type} = $cur_type;
				$properties{$cur_property}{c_type} = $cur_c_type;
				@{$properties{$cur_property}{ui_selector}} = ();
			}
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
		if ($line =~ /-- stepped\s*=\s*true/) {
			$properties{$cur_property}{c_type} = "int";
			$properties{$cur_property}{decimals} = 0;
		}
		if ($line =~ /-- data_to_gui\s*=\s*(.*)/) {
			$properties{$cur_property}{data_to_gui} = $1;
		}
		if ($line =~ /-- gui_to_data\s*=\s*(.*)/) {
			$properties{$cur_property}{gui_to_data} = $1;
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

# scan dsp
scan_dsp();

if (-e $hdgui_lua and -e $main_cpp and (stat($hdgui_lua))[9] <= (stat($main_cpp))[9] and (stat($0))[9] <= (stat($main_cpp))[9]) {
	print "Generation up to date\n";
	exit 0;
}

print "Generating...\n";

my $space4 = "    ";
my $space8 = "        ";
my $space12 = "            ";
my $space16 = "                ";

# Generate Motherboard Def
my @mbd = ();

push @mbd, "-- $project_name Properties Script";
push @mbd, "-- Copyright 2017 Blamsoft, Inc.";
push @mbd, "format_version = \"1.0\"";
push @mbd, "";

# custom properties
my $property_tag = 200;

push @mbd, "custom_properties = jbox.property_set{";
push @mbd, "    document_owner = {";
push @mbd, "        properties = {";

custom_properties("document_owner");

push @mbd, '        },';
push @mbd, '    },';
push @mbd, '    rtc_owner = {';
push @mbd, '        properties = {';
push @mbd, $space12.'instance = jbox.native_object{';
push @mbd, $space16."property_tag = $property_tag,";
$property_tag++;
push @mbd, $space16.'default = {"Instance", {}}';
push @mbd, $space12.'},';
push @mbd, '        }';
push @mbd, '    },';
push @mbd, '    rt_owner = {';
push @mbd, '        properties = {';

custom_properties("rt_owner");

push @mbd, '        }';
push @mbd, '    }';
push @mbd, '}';
push @mbd, '';

sub custom_properties {
	foreach my $cur_property (@property_keys) {
		if ($cur_property =~ /builtin_/) {
			next;
		}
		if ($_[0] eq "document_owner" and $properties{$cur_property}{rt_owner}) {
			next;
		}
		if ($_[0] eq "rt_owner" and !$properties{$cur_property}{rt_owner}) {
			next;
		}
		push @mbd, $space12."$cur_property = jbox.$properties{$cur_property}{type}\{";
		push @mbd, $space16."property_tag = $property_tag,";
		if ($properties{$cur_property}{type} eq "number") { 
			if ($properties{$cur_property}{default}) {
				push @mbd, $space16."default = $properties{$cur_property}{default},";
			}
			else {
				push @mbd, $space16."default = 0,";
			}
		}
		if ($properties{$cur_property}{type} eq "boolean") { 
			if ($properties{$cur_property}{default}) {
				push @mbd, $space16."default = $properties{$cur_property}{default},";
			}
			else {
				push @mbd, $space16."default = false,";
			}
		}
		if (@{$properties{$cur_property}{ui_selector}}) {
			push @mbd, $space16."steps = ".@{$properties{$cur_property}{ui_selector}}.",";
		}
		if ($properties{$cur_property}{max}) {
			if ($properties{$cur_property}{c_type} eq "int") { 
				my $steps = $properties{$cur_property}{max}-$properties{$cur_property}{min}+1; 
				push @mbd, $space16."steps = $steps,";
			}
			my $decimals = 0;
			if ($properties{$cur_property}{decimals}) {
				$decimals = $properties{$cur_property}{decimals};
			}
			push @mbd, $space16.'ui_type = jbox.ui_linear{';
			push @mbd, $space16."    min = $properties{$cur_property}{min},";
			push @mbd, $space16."    max = $properties{$cur_property}{max},";
			push @mbd, $space16."    units = {";
			my $units = "";
			if ($properties{$cur_property}{units}) {
				$units = " $properties{$cur_property}{units}";
			}
			push @mbd, $space16."        {min_value=0, unit = {template=jbox.ui_text(\"^0$units\"), base=1, default=true}, decimals=$decimals},";
			push @mbd, $space16."    },";
			push @mbd, $space16."},";
		}	
		if ($properties{$cur_property}{ui_name}) {
			push @mbd, $space16."ui_name = jbox.ui_text(\"$properties{$cur_property}{ui_name}\"),";
		}
		else {
			#error("$cur_property has no ui_name\n");
		}
		if (@{$properties{$cur_property}{ui_selector}}) {
			push @mbd, $space16."ui_type = jbox.ui_selector{";
			foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
				push @mbd, $space16.'    jbox.ui_text("'.$selector_text.'"),';
			}
			push @mbd, $space16."},";
		}
		if ($properties{$cur_property}{type} eq "boolean") {
			push @mbd, $space16.'ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},';
		}
		if ($properties{$cur_property}{gui_to_data}) {
			push @mbd, $space16.'ui_type = jbox.ui_nonlinear({';
			push @mbd, $space16.'    data_to_gui = function(data_value)';
			push @mbd, $space16."        return $properties{$cur_property}{data_to_gui};";
			push @mbd, $space16.'    end,';
			push @mbd, $space16.'    gui_to_data = function(gui_value)';
			push @mbd, $space16."        return $properties{$cur_property}{gui_to_data};";
			push @mbd, $space16.'    end,';
			push @mbd, $space16.'    units = {';
			my $decimals = $properties{$cur_property}{decimals};
			unless ($decimals) {
				$decimals = 0;
			}
			if ($properties{$cur_property}{units}) {
				push @mbd, $space16."        {unit = {template = jbox.ui_text(\"^0 $properties{$cur_property}{units}\"), base=1, default=true}, decimals=$decimals}";
			}
			else {
				push @mbd, $space16."        {unit = {template = jbox.ui_text(\"^0\"), base=1, default=true}, decimals=$decimals}";
			}
			push @mbd, $space16.'    },';
			push @mbd, $space16."})";

		}
		if ($properties{$cur_property}{ui_type} and  $properties{$cur_property}{ui_type} eq "ui_percent") {
			push @mbd, $space16.'ui_type = jbox.ui_percent(),';
		}
		push @mbd, $space12."\},";
		$property_tag++;
	}
}

# midi implementation chart
push @mbd, 'midi_implementation_chart = {';
push @mbd, '    midi_cc_chart = {';

my %reserved_ccs = ();
$reserved_ccs{0} = true; # Bank select MSB
$reserved_ccs{1} = true; # Mod wheel
$reserved_ccs{2} = true; # Breath control
$reserved_ccs{3} = true; # <internal>
$reserved_ccs{6} = true; # Data entry MSB
$reserved_ccs{9} = true; # <internal>
$reserved_ccs{11} = true; # Expression
$reserved_ccs{32} = true; # Bank select LSB
$reserved_ccs{38} = true; # Data entry LSB
$reserved_ccs{64} = true; # Sustain
$reserved_ccs{96} = true; # <internal>
$reserved_ccs{97} = true; # <internal>
$reserved_ccs{98} = true; # <internal>
$reserved_ccs{99} = true; # <internal>
$reserved_ccs{100} = true; # <internal>
$reserved_ccs{101} = true; # <internal>
$reserved_ccs{120} = true; # Channel mode message
$reserved_ccs{121} = true; # Channel mode message
$reserved_ccs{122} = true; # Channel mode message
$reserved_ccs{123} = true; # Channel mode message
$reserved_ccs{124} = true; # Channel mode message
$reserved_ccs{125} = true; # Channel mode message
$reserved_ccs{126} = true; # Channel mode message
$reserved_ccs{127} = true; # Channel mode message

my $cc = 0;
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/ or $properties{$cur_property}{rt_owner} or $properties{$cur_property}{performance}) {
		next;
	}
	my $specified_cc = $properties{$cur_property}{midi_cc};
	if ($specified_cc) {
		if ($specified_cc eq "none") {
			next;
		}
		while ($reserved_ccs{$specified_cc}) {
			$specified_cc++;
			while ($specified_ccs{$specified_cc}) {
				$specified_cc++;
			}
		}
		push @mbd, "        [$specified_cc]  = \"/custom_properties/$cur_property\",";
		$reserved_ccs{$specified_cc} = true;
	}
}
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/ or $properties{$cur_property}{rt_owner} or $properties{$cur_property}{performance}) {
		next;
	}
	my $specified_cc = $properties{$cur_property}{midi_cc};
	if (!$specified_cc) {
		while ($reserved_ccs{$cc}) {
			$cc++;
		}
		push @mbd, "        [$cc]  = \"/custom_properties/$cur_property\",";
		$reserved_ccs{$cc} = true;
	}
}

push @mbd, '    }';
push @mbd, '}';
push @mbd, '';

# remote implementation chart
push @mbd, 'remote_implementation_chart = {';

foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/ or $properties{$cur_property}{rt_owner} or $properties{$cur_property}{performance}) {
		next;
	}
	if ($properties{$cur_property}{midi_cc} and $properties{$cur_property}{midi_cc} eq "none") {
		next;
	}
	my $n1 = $properties{$cur_property}{ui_name};
	my $n2 = $properties{$cur_property}{short_ui_name};
	my $n3 = $properties{$cur_property}{shortest_ui_name};
	if ($n1 and $n2 and $n3) { 
		push @mbd, "    [\"/custom_properties/$cur_property\"] = { internal_name = \"$n1\", short_ui_name = jbox.ui_text(\"$n2\"), shortest_ui_name = jbox.ui_text(\"$n3\")},";
	}
	else {
		error("$cur_property is missing a ui name\n");
	}
}

push @mbd, '}';
push @mbd, '';

# UI Groups
push @mbd, 'ui_groups = {';

foreach my $cur_ui_group (@ui_group_keys) {
	if ($cur_ui_group eq "none") {
		next;
	}
	push @mbd, '    {';
	push @mbd, "        ui_name = jbox.ui_text(\"$cur_ui_group\"),";
	push @mbd, '        properties = {';
	foreach my $cur_property (@{$ui_groups{$cur_ui_group}}) {
		if ($properties{$cur_property}{midi_cc} and $properties{$cur_property}{midi_cc} eq "none") {
			next;
		}
		push @mbd, $space12."\"/custom_properties/$cur_property\",";
	}
	push @mbd, '        }';
	push @mbd, '    },';
}

push @mbd, '}';
push @mbd, '';

# Audio Inputs
push @mbd, 'audio_inputs = {';

foreach my $cur_audio_input (@audio_input_keys) {
	push @mbd, "    $cur_audio_input = jbox.audio_input{";
	if ($audio_inputs{$cur_audio_input}{ui_name}) {
		push @mbd, "        ui_name = jbox.ui_text(\"$audio_inputs{$cur_audio_input}{ui_name}\")";
	}
	else {
		error("Audio input $cur_audio_input is missing ui_name\n");
	}
	push @mbd, '    },';
}

push @mbd, '}';
push @mbd, '';

# Audio Outputs
push @mbd, 'audio_outputs = {';

foreach my $cur_audio_output (@audio_output_keys) {
	push @mbd, "    $cur_audio_output = jbox.audio_output{";
	if ($audio_outputs{$cur_audio_output}{ui_name}) {
		push @mbd, "        ui_name = jbox.ui_text(\"$audio_outputs{$cur_audio_output}{ui_name}\")";
	}
	else {
		error("Audio output $cur_audio_output is missing ui_name\n");
	}
	push @mbd, '    },';
}

push @mbd, '}';
push @mbd, '';

# CV Inputs
push @mbd, 'cv_inputs = {';

foreach my $cur_cv_input (@cv_input_keys) {
	push @mbd, "    $cur_cv_input = jbox.cv_input{";
	if ($cv_inputs{$cur_cv_input}{ui_name}) {
		push @mbd, "        ui_name = jbox.ui_text(\"$cv_inputs{$cur_cv_input}{ui_name}\")";
	}
	else {
		error("CV input $cur_cv_input is missing ui_name\n");
	}
	push @mbd, '    },';
}

push @mbd, '}';
push @mbd, '';

# CV Outputs
push @mbd, 'cv_outputs = {';

foreach my $cur_cv_output (@cv_output_keys) {
	push @mbd, "    $cur_cv_output = jbox.cv_output{";
	if ($cv_outputs{$cur_cv_output}{ui_name}) {
		push @mbd, "        ui_name = jbox.ui_text(\"$cv_outputs{$cur_cv_output}{ui_name}\")";
	}
	else {
		error("CV output $cur_cv_output is missing ui_name\n");
	}
	push @mbd, '    },';
}

push @mbd, '}';
push @mbd, '';

# Routing
if (@audio_input_keys and $device_type eq "effect") {
	push @mbd, 'jbox.add_stereo_audio_routing_pair{';
	push @mbd, "    left = \"/audio_inputs/$audio_input_keys[0]\",";
	push @mbd, "    right = \"/audio_inputs/$audio_input_keys[1]\",";
	push @mbd, '}';
	push @mbd, '';
}

push @mbd, 'jbox.add_stereo_audio_routing_pair{';
push @mbd, "    left = \"/audio_outputs/$audio_output_keys[0]\",";
push @mbd, "    right = \"/audio_outputs/$audio_output_keys[1]\",";
push @mbd, '}';
push @mbd, '';

if (@audio_input_keys and $device_type eq "effect") {
	push @mbd, 'jbox.add_stereo_effect_routing_hint{';
	push @mbd, '    type = "mixing_stereo",';
	push @mbd, "    left_input = \"/audio_inputs/$audio_input_keys[0]\",";
	push @mbd, "    right_input = \"/audio_inputs/$audio_input_keys[1]\",";
	push @mbd, "    left_output = \"/audio_outputs/$audio_output_keys[0]\",";
	push @mbd, "    right_output = \"/audio_outputs/$audio_output_keys[1]\",";
	push @mbd, '}';
	push @mbd, '';
}
else {
	push @mbd, 'jbox.add_stereo_instrument_routing_hint{';
	push @mbd, "    left_output = \"/audio_outputs/$audio_output_keys[0]\","; 
	push @mbd, "    right_output = \"/audio_outputs/$audio_output_keys[1]\",";
	push @mbd, '}';
	push @mbd, '';
}

if (@audio_input_keys and $device_type eq "effect") {
	push @mbd, 'jbox.add_stereo_audio_routing_target{';
	push @mbd, '    signal_type = "normal",';
	push @mbd, "    left = \"/audio_inputs/$audio_input_keys[0]\",";
	push @mbd, "    right = \"/audio_inputs/$audio_input_keys[1]\",";
	push @mbd, '    auto_route_enable = true,';
	push @mbd, '}';
	push @mbd, '';
}

push @mbd, 'jbox.add_stereo_audio_routing_target{';
push @mbd, '    signal_type = "normal",';
push @mbd, "    left = \"/audio_outputs/$audio_output_keys[0]\",";
push @mbd, "    right = \"/audio_outputs/$audio_output_keys[1]\",";
push @mbd, '    auto_route_enable = true,';
push @mbd, '}';
push @mbd, '';

if (@audio_input_keys) {
	if (@audio_input_keys == 1) {
		push @mbd, 'jbox.set_effect_auto_bypass_routing {';
		push @mbd, "    {\"/audio_inputs/$audio_input_keys[0]\", \"/audio_outputs/$audio_output_keys[0]\"},";
		push @mbd, "    {\"/audio_inputs/$audio_input_keys[0]\", \"/audio_outputs/$audio_output_keys[1]\"},";
		push @mbd, '}';
	}
	else {
		push @mbd, 'jbox.set_effect_auto_bypass_routing {';
		push @mbd, "    {\"/audio_inputs/$audio_input_keys[0]\", \"/audio_outputs/$audio_output_keys[0]\"},";
		push @mbd, "    {\"/audio_inputs/$audio_input_keys[1]\", \"/audio_outputs/$audio_output_keys[1]\"},";
		push @mbd, '}';
	}
	push @mbd, '';
}

if (@cv_input_keys and $device_type eq "instrument") {
	push @mbd, 'jbox.add_cv_routing_target{';
	push @mbd, '    signal_type = "gate",';
	push @mbd, '    path = "/cv_inputs/cv_in_gate",';
	push @mbd, '    auto_route_enable = true';
	push @mbd, '}';
	push @mbd, '';
	push @mbd, 'jbox.add_cv_routing_target{';
	push @mbd, '    signal_type = "pitch",';
	push @mbd, '    path = "/cv_inputs/cv_in_note",';
	push @mbd, '    auto_route_enable = true';
	push @mbd, '}';
	push @mbd, '';
	push @mbd, 'jbox.add_cv_routing_target{';
	push @mbd, '    signal_type = "pitch_wheel",';
	push @mbd, '    path = "/cv_inputs/cv_in_pitch",';
	push @mbd, '    auto_route_enable = true';
	push @mbd, '}';
	push @mbd, '';
	push @mbd, 'jbox.add_cv_routing_target{';
	push @mbd, '    signal_type = "mod_wheel",';
	push @mbd, '    path = "/cv_inputs/cv_in_mw",';
	push @mbd, '    auto_route_enable = true';
	push @mbd, '}';
}

open (MYFILE, ">$motherboard_def_lua");
foreach my $line (@mbd) {
	print MYFILE $line."\n";
}
print MYFILE "\n";
close MYFILE;

# Generate Properties.h
my @data_class = ();
my @constructor = ();

push @data_class, "// $project_name Properties";
push @data_class, "// Copyright 2017 Blamsoft, Inc.";
push @data_class, "#define my_fabs(a) (((a) < 0) ? -(a) : (a))"; 

my @members;

# create defines
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	my $i = 0;
	foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
		my $text = "$cur_property\_$selector_text";
		$text =~ s/'//g;
		$text =~ s/\//_/g;
		$text =~ s/ /_/g;
		$text =~ s/\+/_/g;
		$text =~ s/\-/MINUS/g;
		$text =~ s/\.//g;
		$text =~ s/(\w)/\U$1/g; 
		push @data_class, "#define $text $i";
		$i++;
	}
}
push @data_class, '';
push @data_class, 'class data_t {';
push @data_class, 'private:';
push @data_class, '    int counter;';
push @data_class, 'public:';
push @data_class, '    // environment';
push @data_class, '    int master_tune;';
push @members, "master_tune";
push @data_class, "    $fp_type master_tune_value;";
push @members, "master_tune_value";
push @data_class, '    int system_sample_rate;';
push @members, "system_sample_rate";
push @data_class, '    // transport';
push @data_class, "    $fp_type tempo;";
push @members, "tempo";
push @data_class, "    $fp_type play_pos;";
push @members, "play_pos";
push @data_class, '    // custom_properties';
push @constructor, $space8.'// custom_properties';

foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{c_type}) {
		my $name = $cur_property;
		$name =~ s/builtin_//;
		if ($properties{$cur_property}{c_type} eq "char *") {
			push @data_class, "    char ${name}[1024];";
		}
		else {
			push @data_class, "    $properties{$cur_property}{c_type} $name;";
			if ($properties{$cur_property}{c_type} eq "$fp_type") {
				my $default = $properties{$cur_property}{default};
				#if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
				if (false) {
					my $min = $properties{$cur_property}{min};
					my $max = $properties{$cur_property}{max};
					my $range = $max - $min;
					$range = sprintf("%f", $range);
					my $formula;
					if ($default) {
						$formula = "($default - $min)/$range";
					}
					else {
						$formula = "(0 - $min)/$range";
					}
					push @constructor, $space8."$name($formula),";
				}
				else {
					if ($default) {
						push @constructor, $space8."$name($default),";
					}
					else {
						push @constructor, $space8."$name(0.0),";
					}
				}
			}
			elsif ($properties{$cur_property}{c_type} eq "bool") {
				push @constructor, $space8."$name(false),";
			}
			else {
				my $default = $properties{$cur_property}{default};
				if ($default) {
					push @constructor, $space8."$name($default),";
				}
				else {
					push @constructor, $space8."$name(0),";
				}
			}
			push @members, $name;
		}
	}
	else {
		error("$cur_property has no c_type\n");
	}
}

push @data_class, '    // connections';
push @constructor, $space8.'// connections';

foreach my $cur_audio_input (@audio_input_keys) {
	push @data_class, "    bool $cur_audio_input"."_connected;";
	push @members, $cur_audio_input."_connected";
	push @constructor, $space8."$cur_audio_input"."_connected(false),"; 
}
foreach my $cur_audio_output (@audio_output_keys) {
	push @data_class, "    bool $cur_audio_output"."_connected;";
	push @members, $cur_audio_output."_connected";
	push @constructor, $space8."$cur_audio_output"."_connected(false),"; 
}
foreach my $cur_cv_input (@cv_input_keys) {
	push @data_class, "    bool $cur_cv_input"."_connected;";
	push @members, $cur_cv_input."_connected";
	push @constructor, $space8."$cur_cv_input"."_connected(false),";
}
foreach my $cur_cv_output (@cv_output_keys) {
	push @data_class, "    bool $cur_cv_output"."_connected;";
	push @members, $cur_cv_output."_connected";
	push @constructor, $space8."$cur_cv_output"."_connected(false),";
}

push @data_class, '    // cv in values';
push @constructor, $space8.'// cv in values';

foreach my $cur_cv_input (@cv_input_keys) {
	push @data_class, "    $fp_type $cur_cv_input"."_value;";
	push @members, $cur_cv_input."_value";
	push @constructor, $space8.$cur_cv_input."_value(0.0),";
}

push @data_class, '    // processed values';
push @constructor, $space8.'// processed values';

my %processed = ();
foreach my $cur_property (@property_keys) {
	my $_with_cv = "";
	if ($properties{$cur_property}{cv_property}) {
		$_with_cv = "_with_cv";
	}
	my $_with_mod = "";
	if ($properties{$cur_property}{mod_destination}) {
		$_with_mod = "_with_mod";
	} 
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{iir}) {
		push @data_class, "    $fp_type $cur_property"."${_with_cv}${_with_mod}_filtered;";
		push @members, $cur_property."${_with_cv}${_with_mod}_filtered";
		my $default = $properties{$cur_property}{default};
		#if ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		if (false) {
			my $min = $properties{$cur_property}{min};
			my $max = $properties{$cur_property}{max};
			my $range = $max - $min;
			$range = sprintf("%f", $range);
			my $formula;
			if ($default) {
				$formula = "($default - $min)/$range";
			}
			else {
				$formula = "(0 - $min)/$range";
			}
			push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_filtered($formula),";
		}
		else {
			if ($default) {
				push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_filtered($default),";
			}
			else {
				push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_filtered(0.0),";
			}
		}
		$processed{$cur_property} = true;
	}
	if ($properties{$cur_property}{data_to_gui} or $properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		unless ($properties{$cur_property}{value_gen_none}) {
			if ($properties{$cur_property}{c_type} eq "int") {
				push @data_class, "    int $cur_property"."${_with_cv}${_with_mod}_value;";
				push @members, $cur_property."$_with_cv\_value";
				my $default = $properties{$cur_property}{default};
				if ($default) {
					push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_value($default),";
				}
				else {
					push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_value(0),";
				}     
			}
			else {
				push @data_class, "    $fp_type $cur_property"."${_with_cv}${_with_mod}_value;";
				push @members, $cur_property."${_with_cv}${_with_mod}_value";
				my $default = $properties{$cur_property}{default};
				my $formula = $properties{$cur_property}{data_to_gui};
				if ($formula) {
					$formula =~ s/math\.//g;
					if ($default) {
						$formula =~ s/data_value/$default/g;
					}
					else {
						$formula =~ s/data_value/0.0/g;
					}
					$formula =~ s/([0-9]\.[0-9]*)/${1}f/g;
					$formula =~ s/pow/powf/;
					push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_value($formula),";
				}
				elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
					my $min = $properties{$cur_property}{min};
					my $max = $properties{$cur_property}{max};
					my $range = $max - $min;
					$range = sprintf("%f", $range);
					my $formula;
					if ($default) {
						$formula = "$min + $default*$range";
					}
					else {
						$formula = "$min + 0*$range";
					}
					push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_value($formula),";
				}
				else {
					if ($default) {
						push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_value($default),";
					}
					else {
						push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_value(0.0),";
					}
				}
			}
		}
		$processed{$cur_property} = true;
	}
	if ($properties{$cur_property}{data_to_gui} and $properties{$cur_property}{data_to_gui} =~ /pow/) { 
		if ($properties{$cur_property}{iir}) {
			push @data_class, "    $fp_type $cur_property"."${_with_cv}${_with_mod}_filtered_prev;";
			push @members, "$cur_property${_with_cv}${_with_mod}_filtered_prev";
			push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_filtered_prev(-1.0),";
		}
		else {
			my $c_type = $properties{$cur_property}{c_type};
			push @data_class, "    $c_type $cur_property"."${_with_cv}${_with_mod}_prev;";
			push @members, $cur_property."$_with_cv\_prev";
			if ($c_type eq "$fp_type") {
				push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_prev(-1.0),";
			}
			elsif ($c_type eq "bool") {
				push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_prev(false),";
			} 
			else {
				push @constructor, $space8."$cur_property"."${_with_cv}${_with_mod}_prev(-1),";
			}
		}
	}
}

foreach my $cur_cv_input (@cv_input_keys) {
	if ($cv_inputs{$cur_cv_input}{iir}) {
		push @data_class, "    $fp_type $cur_cv_input"."_filtered;";
		push @members, $cur_cv_input."_filtered";
		push @constructor, $space8."$cur_cv_input"."_filtered(0.0),";
		$processed{$cur_cv_input} = true;
	}
}

# Detect CV Modified Properties
my %cv_applied = ();
foreach my $cv_input (@cv_input_keys) {
	foreach my $cur_property (@{$cv_inputs{$cv_input}{properties}}) {
		if (!$cv_applied{$cur_property}) {
			$cv_applied{$cur_property} = true;
		}
	}
}

foreach my $cur_property (@property_keys) {
	if ($cv_applied{$cur_property} or $properties{$cur_property}{mod_destination}) {   
		my $mod_postfix = "";
		if ($cv_applied{$cur_property}) {
			$mod_postfix = $mod_postfix."_with_cv";
		}
		if ($properties{$cur_property}{mod_destination}) {
			$mod_postfix = $mod_postfix."_with_mod";
		}
		my $c_type = $properties{$cur_property}{c_type};
		if ($c_type) {
			push @data_class, "    $c_type $cur_property$mod_postfix;";
		}
		else {
			error("$cur_property has no c_type\n");
		}
		push @members, $cur_property.$mod_postfix;
		my $default = $properties{$cur_property}{default};
		my $formula = $properties{$cur_property}{data_to_gui};
		if ($formula) {
			#$formula =~ s/math\.//g;
			#if ($default) {
			#	$formula =~ s/data_value/$default/g;
			#}
			#else {
			#	$formula =~ s/data_value/0.0/g;
			#}
			#$formula =~ s/([0-9]\.[0-9]*)/${1}f/g;
			#$formula =~ s/pow/powf/;
			if ($default) {
				push @constructor, $space8."$cur_property$mod_postfix($default),";
			}
			else {
				push @constructor, $space8."$cur_property$mod_postfix(0.0),";
			}
		}
		elsif ($c_type and $c_type eq "$fp_type") {
			if ($default) {
				push @constructor, $space8."$cur_property$mod_postfix($default),";
			}
			else {
				push @constructor, $space8."$cur_property$mod_postfix(0.0),";
			}
		}
		else {
			if ($default) {
				push @constructor, $space8."$cur_property$mod_postfix($default),";
			}
			else {
				push @constructor, $space8."$cur_property$mod_postfix(0),";
			}
		}
	}
}

push @data_class, '    // constructor';
push @data_class, '    data_t(void) :';
push @data_class, '        counter(0),';
push @data_class, '        // environment';
push @data_class, "        master_tune(0),";
push @data_class, "        master_tune_value(0.0),";
push @data_class, "        system_sample_rate(44100),";
push @data_class, '        // transport';
push @data_class, "        tempo(128.0),";
push @data_class, "        play_pos(0.0),";
push @data_class, @constructor;
while (@data_class[@data_class-1] =~ /\/\//) {
	pop @data_class;
}
@data_class[@data_class-1] =~ s/,/ {/;
push @data_class, '    }';
push @data_class, '';
push @data_class, '    // copy';
push @data_class, '    void copy(data_t *newData) {';
foreach my $member (@members) {
	push @data_class, "        $member = newData->$member;";
}
push @data_class, '    }';

push @data_class, '    // tick';
push @data_class, '    void tick(int divider) {';
#push @data_class, '    void tick(int divider) {';
push @data_class, '        if (counter == 0) {';
push @data_class, '            counter = divider;';
push @data_class, '            counter--;';
push @data_class, '        }';
push @data_class, '        else {';
push @data_class, '            counter--;';
push @data_class, '            return;';
push @data_class, '        }';
# Calculate filtered properties and cv inputs
push @data_class, $space8.'// Calculate filtered properties and ranged values';
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	my $_with_cv = "";
	if ($properties{$cur_property}{cv_property}) {
		$_with_cv = "_with_cv";
	}
	my $_with_mod = "";
	if ($properties{$cur_property}{mod_destination}) {
		$_with_mod = "_with_mod";
	} 
	if ($properties{$cur_property}{iir}) {
		my $name = "$cur_property";
		if ($cv_applied{$cur_property} and $properties{$cur_property}{mod_destination}) {
			$name = "$cur_property\_with_cv_with_mod";
		}
		elsif ($cv_applied{$cur_property}) {
			$name = "$cur_property\_with_cv";
		}
		elsif ($properties{$cur_property}{mod_destination}) {
			$name = "$cur_property\_with_mod";
		}
		my $iir = 1.0 - $properties{$cur_property}{iir};
		push @data_class, $space8."if (my_fabs(*(int*)&$cur_property${_with_cv}${_with_mod}_filtered - *(int*)&$name) > 300) {";
		push @data_class, $space8."    if ($cur_property${_with_cv}${_with_mod}_filtered < 1e-12 && $name == 0.0) {";
		push @data_class, $space8."        $cur_property${_with_cv}${_with_mod}_filtered = 0.0;";
		push @data_class, $space8."    }";
		#push @data_class, $space8."    $cur_property${_with_cv}${_with_mod}_filtered = (${iir}f*44100.0f/system_sample_rate)*$name + (1.0f - ${iir}f*44100.0f/system_sample_rate)*$cur_property${_with_cv}${_with_mod}_filtered;";
		push @data_class, $space8."    $cur_property${_with_cv}${_with_mod}_filtered = ${iir}f*$name + (1.0f - ${iir}f)*$cur_property${_with_cv}${_with_mod}_filtered;"; 
		push @data_class, $space8."}";
	}
}
foreach my $cur_cv_input (@cv_input_keys) {
	if ($cv_inputs{$cur_cv_input}{iir}) {
		my $name = "$cur_cv_input\_value";
		my $iir = 1.0 - $cv_inputs{$cur_cv_input}{iir};
		push @data_class, $space8."if ($cur_cv_input\_connected && ($cur_cv_input\_filtered != $name)) {";
		#push @data_class, $space8."    $cur_cv_input\_filtered = (${iir}f*44100.0f/system_sample_rate)*$name + (1.0f - ${iir}f*44100.0f/system_sample_rate)*$cur_cv_input\_filtered;";
		push @data_class, $space8."    $cur_cv_input\_filtered = ${iir}f*$name + (1.0f - ${iir}f)*$cur_cv_input\_filtered;";
		push @data_class, $space8."}"
	}
}
# Create values filtered
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	my $formula;
	if ($properties{$cur_property}{data_to_gui}) {
		$formula = $properties{$cur_property}{data_to_gui};
	}
	elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		my $min = $properties{$cur_property}{min};
		my $max = $properties{$cur_property}{max};
		my $range = $max - $min;
		$formula = "$min + $range*data_value"; 
	}
	if ($formula and !$properties{$cur_property}{value_gen_none}) {
		$formula =~ s/math\.//g;
		$formula =~ s/([0-9]\.[0-9]*)/${1}f/g;
		if ($properties{$cur_property}{iir}) {
			my $_with_cv = "";
			if ($properties{$cur_property}{cv_property}) {
				$_with_cv = "_with_cv";
			}
			my $_with_mod = "";
			if ($properties{$cur_property}{mod_destination}) {
				$_with_mod = "_with_mod";
			} 
			my $name = "$cur_property${_with_cv}${_with_mod}_filtered";
			$formula =~ s/data_value/$name/g;
			if ($formula =~ /pow/) {
				$formula =~ s/pow/powf/;
				push @data_class, $space8."if ($name != $name\_prev) {";	
				push @data_class, $space8."    $cur_property${_with_cv}${_with_mod}_value = $formula;";
				push @data_class, $space8."    $name\_prev = $name;";
				push @data_class, $space8."}";					
			}
			else {
				push @data_class, $space8."$cur_property${_with_cv}${_with_mod}_value = $formula;";
			}
		}
	}
}
push @data_class, '    }';
push @data_class, '};';
push @data_class, '';

open (MYFILE, ">$properties_h");
foreach my $line (@data_class) {
	print MYFILE $line."\n";
}
print MYFILE "\n";
close MYFILE;

# Generate Outputs.h
my @outputs_class = ();

push @outputs_class, "// $project_name Outputs";
push @outputs_class, "// Copyright 2017 Blamsoft, Inc.";

@constructor = ();
my @copy_function = ();
push @outputs_class, 'class outputs_t {';
push @outputs_class, 'public:';
push @outputs_class, '    // custom_properties';

foreach my $cur_property (@property_keys) {
	if (!$properties{$cur_property}{rt_owner}) {
		next;
	}
	if ($properties{$cur_property}{c_type}) {
		my $name = $cur_property;
		$name =~ s/builtin_//;
		push @outputs_class, "    $properties{$cur_property}{c_type} $name;";
		if ($properties{$cur_property}{c_type} eq "int") {
			push @constructor, $space8."$name(0),";
		}
		else {
			push @constructor, $space8."$name(0.0),";
		}
		push @copy_function, $space8."$name = newData->$name;";
	}
	else {
		error("$cur_property has no c_type\n");
	}
}

push @outputs_class, '    // cv out values';
foreach my $cur_cv_output (@cv_output_keys) {
	push @outputs_class, "    float $cur_cv_output;";
	push @constructor, $space8."$cur_cv_output(0.0),";
	push @copy_function, $space8."$cur_cv_output = newData->$cur_cv_output;";
}

push @outputs_class, '    // constructor';
push @outputs_class, '    outputs_t(void) :';
push @outputs_class, @constructor;	
@outputs_class[@outputs_class-1] =~ s/,//;
push @outputs_class, '    {}';

push @outputs_class, '    // copy';
push @outputs_class, '    void copy(outputs_t *newData) {';
foreach my $line (@copy_function) {
	push @outputs_class, $line;
}
push @outputs_class, '    }';

push @outputs_class, '};';
push @outputs_class, '';

open (MYFILE, ">$outputs_h");
foreach my $line (@outputs_class) {
	print MYFILE $line."\n";
}
print MYFILE "\n";
close MYFILE;


# Generate main.cpp
my @main = ();

push @main, "// $project_name Main";
push @main, "// Copyright 2017 Blamsoft, Inc.";

push @main, '#include <stdlib.h>';
push @main, '#include <math.h>';
push @main, '#include "Jukebox.h"';
push @main, '#include "debug.h"';
push @main, '#include "properties.h"';
push @main, '#include "outputs.h"';
push @main, '#include "dsp.h"';
if ($lcd) {
	push @main, '#include "lcd.h"';
}
push @main, '';

# tagIndex
push @main, 'enum tagIndex {';
push @main, '    // custom_properties';
push @main, '    instance,';

foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	push @main, "    $cur_property,";
}

push @main, '    sizeofTags,';
push @main, '};';
push @main, '';

# CreateTagTable
push @main, 'static void CreateTagTable(int *tags) {';
push @main, '    // Custom Properties';
push @main, '    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");';
push @main, '    // Instance';
push @main, '    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");';
push @main, '    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);';
push @main, '    tags[instance] = (int)propertyTag;';

foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		next;
	}
	if ($properties{$cur_property}{ui_name}) {
		push @main, "    // $properties{$cur_property}{ui_name}";
	}
	push @main, "    propertyRef = JBox_MakePropertyRef(customPropertiesRef, \"$cur_property\");";
	push @main, "    propertyTag = JBox_GetPropertyTag(propertyRef);";
	push @main, "    tags[$cur_property] = (int)propertyTag;";
}

push @main, '}';
push @main, '';

# buffers struct
push @main, 'typedef struct buffers {';
push @main, '    // buffers';

foreach my $cur_audio_output (@audio_output_keys) {
	my $name = $cur_audio_output;
	$name  =~ s/_out//;
	push @main, "    TJBox_AudioSample *$name"."_samples;";
}
foreach my $cur_audio_output (@audio_output_keys) {
	my $name = $cur_audio_output;
	$name  =~ s/_out//;
	push @main, "    TJBox_AudioSample *$name"."_samples_prev;";
}
foreach my $cur_audio_input (@audio_input_keys) {
	push @main, "    TJBox_Value $cur_audio_input"."_buffer;";
}
foreach my $cur_audio_output (@audio_output_keys) {
	push @main, "    TJBox_Value $cur_audio_output"."_buffer;";
}
foreach my $cur_audio_input (@audio_input_keys) {
	push @main, "    int $cur_audio_input"."_sample_count;";
}
foreach my $cur_audio_output (@audio_output_keys) {
	push @main, "    int $cur_audio_output"."_sample_count;";
}

push @main, '} buffers_t;';
push @main, '';

# instance struct
push @main, 'typedef struct instance {';
push @main,	'    int tags[sizeofTags];';
push @main,	'    data_t *data_cur;';
push @main,	'    data_t *data_prev;';
push @main,	'    outputs_t *outputs_cur;';
push @main,	'    outputs_t *outputs_prev;';
push @main,	'    buffers_t *buffers;';
push @main,	'    dsp_t *dsp_cur;';
push @main,	'    dsp_t *dsp_prev;';
if ($lcd) {
	push @main,	'    lcd_t *lcd;';
}
push @main,	'    bool crossfade;';
push @main,	'    float crossfade_counter;';
push @main,	'    float crossfade_increment;';
push @main,	'} instance_t;';
push @main, '';

# CreateNativeObject
push @main, 'void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {';
push @main, '    if (iParams) {} // unused';
push @main, '    SetupDebug();';
push @main, '    WriteDebug("CreateNativeObject: %s\n", iOperation);';
push @main, '    instance_t *myInstance = NULL;';
push @main, "    if (*iOperation == 'I' && iParamCount == 0) {";
push @main, '        // instance';
push @main, '        myInstance = new instance_t;';
push @main, '        CreateTagTable(myInstance->tags);';
push @main, '        myInstance->data_cur = new data_t();';
push @main, '        myInstance->data_prev = new data_t();';
push @main, '        myInstance->outputs_cur = new outputs_t();';
push @main, '        myInstance->outputs_prev = new outputs_t();';
push @main, '        myInstance->buffers = new buffers_t;';
push @main, '        #if BLAM_MALLOC';
push @main, '        int alignment = JBox_GetMemoryAlignment();';
push @main, '        #endif';

foreach my $cur_audio_output (@audio_output_keys) {
	my $name = $cur_audio_output;
	$name  =~ s/_out//;
	push @main, "        myInstance->buffers->$name"."_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);";
}
foreach my $cur_audio_output (@audio_output_keys) {
	my $name = $cur_audio_output;
	$name  =~ s/_out//;
	push @main, "        myInstance->buffers->$name"."_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);";
}				  

push @main, '        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);';
push @main, '        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_prev);';
if ($lcd) {
	push @main, '        myInstance->lcd = new lcd_t(myInstance->data);';
}
push @main, '        myInstance->crossfade = false;';
push @main, '        WriteDebug("Created instance! myInstance @ %x\n", myInstance);';
push @main, '    }';
push @main, '    else {';
push @main, '        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);';
push @main, '    }';
push @main, '    return myInstance;';
push @main, '}';
push @main, '';

# Constant Strings
push @main, 'const char *const bool_names[] = {';
push @main, '    "False",';
push @main, '    "True",';
push @main, '};';
push @main, '';

foreach my $cur_property (@property_keys) {
	if (@{$properties{$cur_property}{ui_selector}}) {
		my $name = $cur_property;
		$name =~ s/builtin_//;
		push @main, 'const char* const '.$name.'_names[] = {';
	}
	foreach my $selector_text (@{$properties{$cur_property}{ui_selector}}) {
		push @main, "    \"$selector_text\",";
	}
	if (@{$properties{$cur_property}{ui_selector}}) {
		push @main, '};';
		push @main, '';
	}
}

# RenderRealtime
push @main, 'void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {';
push @main, '    // receive the instance struct';
push @main, '    instance_t *myInstance = (instance_t*)iInstanceData;';
push @main, '    if (!myInstance) {';
push @main, '        WriteDebug("myInstance @ NULL\n");';
push @main, '        return;';
push @main, '    }';
push @main, '    data_t *curData = myInstance->data_cur;';
push @main, '    data_t *prevData = myInstance->data_prev;';
push @main, '    outputs_t *curOutputs = myInstance->outputs_cur;';
push @main, '    outputs_t *prevOutputs = myInstance->outputs_prev;';
push @main, '    buffers_t *myBuffers = myInstance->buffers;';
push @main, '    dsp_t *curDSP = myInstance->dsp_cur;';
push @main, '    dsp_t *prevDSP = myInstance->dsp_prev;';
if ($lcd) {
	push @main, '    lcd_t *myLCD = myInstance->lcd;';
}
push @main, '    // process incoming property changes';
push @main, '    if (iDiffCount > 0) {';
push @main, '        for (int i = 0; i < (int)iDiffCount; i++) {';
if ($device_type eq "instrument") {
	push @main, '            // update note states';
	push @main, '            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {';
	push @main, '                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;';
	push @main, '                int velocity = (int)JBox_GetNumber(value);';
	push @main, '                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);';
	push @main, '                continue;';  
	push @main, '            }';
}
push @main, '            // update curData';
push @main, '            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {';
push @main, '                WriteDebug("Instance! myInstance @ %x\n", myInstance);';
push @main, '            }';
push @main, '            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {';
push @main, '                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;';
push @main, '                curData->master_tune = (int)JBox_GetNumber(master_tune);';
push @main, '                curData->master_tune_value = 440*(float)pow(2, curData->master_tune/1200.0);';
push @main, '                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);';
push @main, '            }';
push @main, '            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {';
push @main, '                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;';
push @main, '                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);';
push @main, '                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);';
push @main, '            }';
push @main, '            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {';
push @main, '                WriteDebug("Instance ID!\n");';
push @main, '            }';
push @main, '            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {';
push @main, '                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;';
push @main, '                float play_pos = (float)JBox_GetNumber(value);';
push @main, '                curDSP->transport(play_pos);';
push @main, '            }';
push @main, '            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {';
push @main, '                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;';
push @main, '                curData->tempo = (float)JBox_GetNumber(tempo);';
push @main, '                WriteDebug("Tempo: %f\n", curData->tempo);';
push @main, '            }';
push @main, '            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {';
push @main, '                curDSP->reset();';
push @main, '            }';

# Crossfade initialization
sub cross_fade {
	push @main, '                if (!myInstance->crossfade) {';
	push @main, '                    // Swap Data';
	push @main, '                    data_t *swapData = prevData;';
	push @main, '                    prevData = curData;';
	push @main, '                    curData = swapData;';
	push @main, '                    // Swap DSP';
	push @main, '                    dsp_t *swapDSP = prevDSP;';
	push @main, '                    prevDSP = curDSP;';
	push @main, '                    curDSP = swapDSP;';
	push @main, '                    // Initialize';
	push @main, '                    curData->copy(prevData);';
	push @main, '                    curDSP->init(prevDSP);';
	push @main, '                    // Start cross fade';
	push @main, '                    myInstance->crossfade = true;';
	push @main, '                    myInstance->crossfade_counter = 0.0;';
	push @main, "                    myInstance->crossfade_increment = (float)$_[0];";
	push @main, '                }';
}

# update curData when properties change

# Custom Properties
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/ or $properties{$cur_property}{rt_owner}) {
		next;
	}
	push @main, $space12."else if (myInstance->tags[$cur_property] == (int)iPropertyDiffs[i].fPropertyTag) {";
	if ($properties{$cur_property}{crossfade}) {
		cross_fade($properties{$cur_property}{crossfade});
	}
	push @main, $space12."    TJBox_Value $cur_property = iPropertyDiffs[i].fCurrentValue;";
	my $ui_name = $properties{$cur_property}{ui_name};
	if (!$ui_name) {
		$ui_name = $cur_property;
		$ui_name =~ s/^(\w)/\U$1/;
	}
	if ($properties{$cur_property}{type} eq "boolean") {
		push @main, $space16."curData->$cur_property = JBox_GetBoolean($cur_property) != 0;";
		push @main, $space16."WriteDebug(\"$ui_name: %s\\n\", bool_names[curData->$cur_property]);";
	}
	elsif ($properties{$cur_property}{type} eq "number" or $properties{$cur_property}{type} =~ /performance/) { 
		push @main, $space16."curData->$cur_property = ($properties{$cur_property}{c_type})JBox_GetNumber($cur_property);";
		if (@{$properties{$cur_property}{ui_selector}}) {
			push @main, $space16."WriteDebug(\"$ui_name: %s\\n\", $cur_property\_names[curData->$cur_property]);";
		}
		elsif ($properties{$cur_property}{c_type} eq "int") {
			push @main, $space16."WriteDebug(\"$ui_name: %d\\n\", curData->$cur_property);";
		}
		elsif ($properties{$cur_property}{c_type} eq "float") {
			push @main, $space16."WriteDebug(\"$ui_name: %f\\n\", curData->$cur_property);";
		}
	}
	else {
		error("Error: Unhandled property type for $cur_property\n");
	}
	push @main, $space12.'}';
}

if (@audio_input_keys) {
	# Audio Input Buffer Properties
	push @main, $space12.'else if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {';
	push @main, $space12.'    TJBox_ObjectRef objectRef;';
	push @main, $space12.'    TJBox_PropertyRef propertyRef;';
	foreach my $audio_input (@audio_input_keys) {				
		push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/audio_inputs/$audio_input\");";
		push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "buffer");';
		push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space16.'    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);';
		push @main, $space16.'    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);';
		push @main, $space16."    WriteDebug(\"$audio_inputs{$audio_input}{ui_name} Buffer! %d samples\\n\", info.fSampleCount);";
		push @main, $space16."    myBuffers->$audio_input\_buffer = value;";
		push @main, $space16."    myBuffers->$audio_input\_sample_count = (int)info.fSampleCount;";
		push @main, $space16.'    continue;';
		push @main, $space16.'}';
	}
	push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
	push @main, $space12.'}';

	# Audio Input Connected	Properties
	push @main, $space12.'else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {';
	push @main, $space12.'    TJBox_ObjectRef objectRef;';
	push @main, $space12.'    TJBox_PropertyRef propertyRef;';
	foreach my $audio_input (@audio_input_keys) {				
		push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/audio_inputs/$audio_input\");";
		push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "connected");';
		push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space16."    TJBox_Value $audio_input\_connected = iPropertyDiffs[i].fCurrentValue;";
		push @main, $space16."    curData->$audio_input\_connected = JBox_GetBoolean($audio_input\_connected) != 0;";
		push @main, $space16."    WriteDebug(\"$audio_inputs{$audio_input}{ui_name} Connected: %s\\n\", bool_names[curData->$audio_input\_connected]);";
		push @main, $space16.'    continue;';
		push @main, $space16.'}';
	}
	push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
	push @main, $space12.'}';
}

# Audio Output Buffer Properties
push @main, $space12.'else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {';
push @main, $space12.'    TJBox_ObjectRef objectRef;';
push @main, $space12.'    TJBox_PropertyRef propertyRef;';
foreach my $audio_output (@audio_output_keys) {				
	push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/audio_outputs/$audio_output\");";
	push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "buffer");';
	push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
	push @main, $space16.'    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);';
	push @main, $space16.'    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);';
	push @main, $space16."    WriteDebug(\"$audio_outputs{$audio_output}{ui_name} Buffer! %d samples\\n\", info.fSampleCount);";
	push @main, $space16."    myBuffers->$audio_output\_buffer = value;";
	push @main, $space16."    myBuffers->$audio_output\_sample_count = (int)info.fSampleCount;";
	push @main, $space16.'    continue;';
	push @main, $space16.'}';
}
push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
push @main, $space12.'}';

# Audio Output Connected Properties
push @main, $space12.'else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {';
push @main, $space12.'    TJBox_ObjectRef objectRef;';
push @main, $space12.'    TJBox_PropertyRef propertyRef;';
foreach my $audio_output (@audio_output_keys) {				
	push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/audio_outputs/$audio_output\");";
	push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "connected");';
	push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
	push @main, $space16."    TJBox_Value $audio_output\_connected = iPropertyDiffs[i].fCurrentValue;";
	push @main, $space16."    curData->$audio_output\_connected = JBox_GetBoolean($audio_output\_connected) != 0;";
	push @main, $space16."    WriteDebug(\"$audio_outputs{$audio_output}{ui_name} Connected: %s\\n\", bool_names[curData->$audio_output\_connected]);";
	push @main, $space16.'    continue;';
	push @main, $space16.'}';
}
push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
push @main, $space12.'}';

# Audio Output DSP Latency Properties
push @main, $space12.'else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {';
push @main, $space12.'    TJBox_ObjectRef objectRef;';
push @main, $space12.'    TJBox_PropertyRef propertyRef;';
foreach my $audio_output (@audio_output_keys) {				
	push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/audio_outputs/$audio_output\");";
	push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");';
	push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
	push @main, $space16."    WriteDebug(\"$audio_outputs{$audio_output}{ui_name} DSP Latency!\\n\");";
	push @main, $space16.'    continue;';
	push @main, $space16.'}';
}
push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
push @main, $space12.'}';

if (@cv_input_keys) {
	# CV Input Value Properties
	push @main, $space12.'else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {';
	push @main, $space12.'    TJBox_ObjectRef objectRef;';
	push @main, $space12.'    TJBox_PropertyRef propertyRef;';
	foreach my $cv_input (@cv_input_keys) {				
		push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/cv_inputs/$cv_input\");";
		push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "value");';
		push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space16."    TJBox_Value $cv_input\_value = iPropertyDiffs[i].fCurrentValue;";
		push @main, $space16."    curData->$cv_input\_value = (float)JBox_GetNumber($cv_input\_value);";
		push @main, $space16."    if (curData->$cv_input\_value > 1.0) curData->$cv_input\_value = 1.0;";
		push @main, $space16."    if (curData->$cv_input\_value < -1.0) curData->$cv_input\_value = -1.0;";
		push @main, $space16."    WriteDebug(\"$cv_inputs{$cv_input}{ui_name} Value: %f\\n\", curData->$cv_input\_value);";
		push @main, $space16.'    continue;';
		push @main, $space16.'}';
	}
	push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
	push @main, $space12.'}';

	# CV Input Connected Properties
	push @main, $space12.'else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {';
	push @main, $space12.'    TJBox_ObjectRef objectRef;';
	push @main, $space12.'    TJBox_PropertyRef propertyRef;';
	foreach my $cv_input (@cv_input_keys) {				
		push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/cv_inputs/$cv_input\");";
		push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "connected");';
		push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space16."    TJBox_Value $cv_input\_connected = iPropertyDiffs[i].fCurrentValue;";
		push @main, $space16."    curData->$cv_input\_connected = JBox_GetBoolean($cv_input\_connected) != 0;";
		push @main, $space16."    WriteDebug(\"$cv_inputs{$cv_input}{ui_name} Connected: %s\\n\", bool_names[curData->$cv_input\_connected]);";
		push @main, $space16.'    continue;';
		push @main, $space16.'}';
	}
	push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
	push @main, $space12.'}';
}

if (@cv_output_keys) {
	# CV Output Value Properties
	push @main, $space12.'else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {';
	push @main, $space12.'    TJBox_ObjectRef objectRef;';
	push @main, $space12.'    TJBox_PropertyRef propertyRef;';
	foreach my $cv_output (@cv_output_keys) {				
		push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/cv_outputs/$cv_output\");";
		push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "value");';
		push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space16."    WriteDebug(\"$cv_outputs{$cv_output}{ui_name} Value!\\n\");";
		push @main, $space16.'    continue;';
		push @main, $space16.'}';
	}
	push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
	push @main, $space12.'}';

	# CV Output Connected Properties
	push @main, $space12.'else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {';
	push @main, $space12.'    TJBox_ObjectRef objectRef;';
	push @main, $space12.'    TJBox_PropertyRef propertyRef;';
	foreach my $cv_output (@cv_output_keys) {				
		push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/cv_outputs/$cv_output\");";
		push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "connected");';
		push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space16."    TJBox_Value $cv_output\_connected = iPropertyDiffs[i].fCurrentValue;";
		push @main, $space16."    curData->$cv_output\_connected = JBox_GetBoolean($cv_output\_connected) != 0;";
		push @main, $space16."    WriteDebug(\"$cv_outputs{$cv_output}{ui_name} Connected: %s\\n\", bool_names[curData->$cv_output\_connected]);";
		push @main, $space16.'    continue;';
		push @main, $space16.'}';
	}
	push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
	push @main, $space12.'}';

	# CV Output DSP Latency Properties
	push @main, $space12.'else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {';
	push @main, $space12.'    TJBox_ObjectRef objectRef;';
	push @main, $space12.'    TJBox_PropertyRef propertyRef;';
	foreach my $cv_output (@cv_output_keys) {				
		push @main, $space16."objectRef = JBox_GetMotherboardObjectRef(\"/cv_outputs/$cv_output\");";
		push @main, $space16.'propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");';
		push @main, $space16.'if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space16."    WriteDebug(\"$cv_outputs{$cv_output}{ui_name} DSP Latency!\\n\");";
		push @main, $space16.'    continue;';
		push @main, $space16.'}';
	}
	push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
	push @main, $space12.'}';
}

# Builtin Properties and Unknown
push @main, $space12.'else {';
foreach my $cur_property (@property_keys) {
	if ($cur_property =~ /builtin_/) {
		# Fix me for more than one
		push @main, $space12.'    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");';
		push @main, $space12.'    TJBox_PropertyRef propertyRef;';
		my $name = $cur_property;
		$name =~ s/builtin_//;
		push @main, $space12."    propertyRef = JBox_MakePropertyRef(customPropertiesRef, \"$cur_property\");";
		push @main, $space12.'    if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {';
		push @main, $space12.'        TJBox_Value value = iPropertyDiffs[i].fCurrentValue;';
		push @main, $space12."        curData->$name = (int)JBox_GetNumber(value);";
		push @main, $space12."        WriteDebug(\"Enable Switch: %s\\n\", $name\_names[curData->$name]);";
		push @main, $space12.'        crossfade = true;';
		push @main, $space12.'        continue;';
		push @main, $space12.'    }';
	}
}
push @main, $space12.'    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);';
push @main, $space12.'}';


push @main, $space8.'}';
push @main, '    }';

# Update LCD
if ($lcd) {
	push @main, '    // Update LCD';
	push @main, '    myLCD->update();';
}

# Create DSP properties
%cv_applied = ();
foreach my $cv_input (@cv_input_keys) {
	foreach my $cur_property (@{$cv_inputs{$cv_input}{properties}}) {
		if ($cur_property) {
			if (!$cv_applied{$cur_property}) {
				my $c_type = $properties{$cur_property}{c_type};
				push @main, $space4."curData->$cur_property\_with_cv = curData->$cur_property;";
				$cv_applied{$cur_property} = true;
			}
		}
	}
} 

# Apply CV Inputs to Properties
push @main, $space4.'// Apply CV In';
foreach my $cv_input (@cv_input_keys) {
	foreach my $property (@{$cv_inputs{$cv_input}{properties}}) {
		my $name = "curData->$property\_with_cv";
		if ($properties{$property}{c_type} eq "bool") {
			push @main, $space4."if (curData->$cv_input\_connected) {";
			push @main, $space4."    $name = curData->$cv_input\_value > 0.5;";
			push @main, $space4.'}';
		}
		elsif ($properties{$property}{c_type} eq "float") {
			push @main, $space4."if (curData->$cv_input\_connected) {";
			push @main, $space4."    if (curData->$cv_input\_value > 0) {";
			push @main, $space4."        $name += curData->$cv_input\_value*(1 - $name);";
			push @main, $space4.'    }';
			push @main, $space4.'    else {';
			push @main, $space4."        $name += curData->$cv_input\_value*$name;";
			push @main, $space4.'    }';
			push @main, $space4.'}';
		}
		else {
			error("CV in $cv_input property unsupported: $property, $properties{$property}{c_type}\n");
		}
	}
}

# Calculate values
push @main, '    // Unfiltered Values';
foreach my $cur_property (@property_keys) {
	if ($properties{$cur_property}{rt_owner}) {
		next;
	}
	my $formula;
	if ($properties{$cur_property}{data_to_gui}) {
		$formula = $properties{$cur_property}{data_to_gui};
	}
	elsif ($properties{$cur_property}{min} or $properties{$cur_property}{max}) {
		if ($properties{$cur_property}{c_type} eq "int") {
			$formula = "data_value";;
		}
		else {
			my $min = $properties{$cur_property}{min};
			my $max = $properties{$cur_property}{max};
			my $range = $max - $min;
			$formula = "$min + $range*data_value";
		} 
	}
	if ($formula) {
		$formula =~ s/math\.//g;
		$formula =~ s/([0-9]*\.[0-9]*)/(float)$1/g;	
		if (!$properties{$cur_property}{iir}) {
			my $name = "curData->$cur_property";
			if ($cv_applied{$cur_property}) {
				my $name = "curData->$cur_property\_with_cv";		
			} 
			$formula =~ s/data_value/$name/;
			if ($formula =~ /pow/) {
				push @main, $space4."if ($name != $name\_prev) {";	
				push @main, $space4."    $name\_value = (float)($formula);";
				push @main, $space4."    $name\_prev = $name;";
				push @main, $space4."}";
			}
			else {
				push @main, $space4."$name\_value = (float)($formula);";
			}
		}
	}
}

# Get Buffer Data
push @main, '    // Get Buffer Data';
my @audio_input_names = ("left", "right");
if ($device_type ne "effect") {
	my $i = 0;
	foreach my $audio_input (@audio_input_keys) {
		if ($i > 1) {
			error("Too many audio inputs\n");
		}
		push @main, "    if (curData->$audio_input\_connected) {";
		push @main, "        JBox_GetDSPBufferData(myBuffers->$audio_input\_buffer, 0, myBuffers->$audio_input\_sample_count, (TJBox_AudioSample *)myBuffers->audio_$audio_input_names[$i]\_samples);";
		push @main, "        if (myInstance->crossfade) {";
		push @main, "            JBox_GetDSPBufferData(myBuffers->$audio_input\_buffer, 0, myBuffers->$audio_input\_sample_count, (TJBox_AudioSample *)myBuffers->audio_$audio_input_names[$i]\_samples_prev);";
		push @main, '        }';
		push @main, '    }';
		$i++;	
	}
}
if ($audio_input_keys[0] and $device_type eq "effect") {
	push @main, '    bool left_channel_active = false;';
	push @main, "    if (curData->$audio_input_keys[0]\_connected && curData->$audio_output_keys[0]\_connected) {";
	push @main, '        if (curData->onoffbypass != 0 || myInstance->left_crossfade_counter != curData->system_sample_rate) { // Not Off';
	push @main, "            JBox_GetDSPBufferData(myBuffers->$audio_input_keys[0]\_buffer, 0, myBuffers->$audio_input_keys[0]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_left_samples);";
	push @main, '            left_channel_active = true;';
	push @main, '            if (myInstance->left_crossfade) {';
	push @main, "                JBox_GetDSPBufferData(myBuffers->$audio_input_keys[0]\_buffer, 0, myBuffers->$audio_input_keys[0]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_left_samples_prev);";
	push @main, '            }';
	push @main, '        }';
	push @main, '    }';
}
 
if ($audio_input_keys[1] and $device_type eq "effect") {
	push @main, '    bool right_channel_active = false;';
	push @main, "    if (curData->$audio_input_keys[1]\_connected && curData->$audio_output_keys[1]\_connected) {";
	push @main, '        if (curData->onoffbypass != 0 || myInstance->right_crossfade_counter != curData->system_sample_rate) { // Not Off';
	push @main, "            JBox_GetDSPBufferData(myBuffers->$audio_input_keys[1]\_buffer, 0, myBuffers->$audio_input_keys[1]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_right_samples);";
	push @main, '            right_channel_active = true;';
	push @main, '            if (myInstance->right_crossfade) {';
	push @main, "                JBox_GetDSPBufferData(myBuffers->$audio_input_keys[1]\_buffer, 0, myBuffers->$audio_input_keys[1]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_right_samples_prev);";
	push @main, '            }';
	push @main, '        }';
	push @main, '    }';
}

# DSP Processing
push @main, '    // DSP Processing';
push @main, '    TJBox_AudioSample *in_samples[] = {myBuffers->audio_left_samples, myBuffers->audio_right_samples};';
push @main, '    TJBox_AudioSample *out_samples[] = {myBuffers->audio_left_samples, myBuffers->audio_right_samples};';
push @main, "    curDSP->process(in_samples, out_samples, BATCH_SIZE);";
push @main, '    if (myInstance->crossfade) {';
push @main, '        // cross fade';
push @main, '        TJBox_AudioSample *in_samples_prev[] = {myBuffers->audio_left_samples_prev, myBuffers->audio_right_samples_prev};';
push @main, '        TJBox_AudioSample *out_samples_prev[] = {myBuffers->audio_left_samples_prev, myBuffers->audio_right_samples_prev};';
push @main, "        prevDSP->process(in_samples_prev, out_samples_prev, BATCH_SIZE);";
push @main, '        for (int i = 0; i < BATCH_SIZE; i++) {';
push @main, '            float cross_fader = (float)myInstance->crossfade_counter/curData->system_sample_rate;';
push @main, '            myBuffers->audio_left_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_left_samples[i] + (1.0-cross_fader)*myBuffers->audio_left_samples_prev[i]);';
push @main, '            myBuffers->audio_right_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_right_samples[i] + (1.0-cross_fader)*myBuffers->audio_right_samples_prev[i]);';
push @main, '            if (myInstance->crossfade_counter < curData->system_sample_rate) {';
push @main, '                myInstance->crossfade_counter += myInstance->crossfade_increment;';
push @main, '            }';
push @main, '        }';
push @main, '        if (myInstance->crossfade_counter >= curData->system_sample_rate) {';
push @main, '            myInstance->crossfade = false;';
push @main, '        }';
push @main, '    }';
push @main, '    // Silence Detection';
push @main, '    bool silent;';
push @main, '    silent = true;';
push @main, "    for (int i = 0; i < myBuffers->$audio_output_keys[0]\_sample_count; i++) {";
push @main, '        if (myBuffers->audio_left_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_left_samples[i] > kJBox_SilentThreshold) {';
push @main, '            silent = false;';
push @main, '            break;';
push @main, '        }';
push @main, '    }';
push @main, '    if (!silent) {';		
push @main, "        JBox_SetDSPBufferData(myBuffers->$audio_output_keys[0]\_buffer, 0, myBuffers->$audio_output_keys[0]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_left_samples);";
if ($audio_input_keys[0] and $device_type eq "effect") {
	push @main, '        if (!curData->audio_in_left_connected) { // mono to stereo';
	push @main, "            JBox_SetDSPBufferData(myBuffers->$audio_output_keys[1]\_buffer, 0, myBuffers->$audio_output_keys[0]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_left_samples);";
	push @main, '        }';
}
push @main, '    }';
push @main, '    silent = true;';
push @main, "    for (int i = 0; i < myBuffers->$audio_output_keys[1]\_sample_count; i++) {";
push @main, '        if (myBuffers->audio_right_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_right_samples[i] > kJBox_SilentThreshold) {';
push @main, '            silent = false;';
push @main, '            break;';
push @main, '        }';
push @main, '    }';
push @main, '    if (!silent) {';		
push @main, "        JBox_SetDSPBufferData(myBuffers->$audio_output_keys[1]\_buffer, 0, myBuffers->$audio_output_keys[1]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_right_samples);";
if ($audio_input_keys[0] and $device_type eq "effect") {
	push @main, '        if (!curData->audio_in_right_connected) { // mono to stereo';
	push @main, "            JBox_SetDSPBufferData(myBuffers->$audio_output_keys[0]\_buffer, 0, myBuffers->$audio_output_keys[0]\_sample_count, (TJBox_AudioSample *)myBuffers->audio_right_samples);";
	push @main, '        }';
}
push @main, '    }';

# Write Outputs
# Diff, Write, Swap
push @main, $space4.'bool outDiff = false;';
push @main, $space4.'// Write RT Owner';
foreach my $cur_property (@property_keys) {
	if (!$properties{$cur_property}{rt_owner}) {
		next;
	}
	push @main, $space4."if (curOutputs->$cur_property != prevOutputs->$cur_property) {";
	push @main, $space4."    TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef(\"/custom_properties\");";
	if ($properties{$cur_property}{c_type} eq "float") {
		push @main, $space8."WriteDebug(\"$properties{$cur_property}{ui_name}: %f\\n\", curOutputs->$cur_property);";
	}
	else {
		push @main, $space8."WriteDebug(\"$properties{$cur_property}{ui_name}: %d\\n\", curOutputs->$cur_property);";
	}
	push @main, $space4."    JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[$cur_property], curOutputs->$cur_property);";
	push @main, $space4."    outDiff = true;";
	push @main, $space4.'}';
}
push @main, $space4.'// Write CV Output';
foreach my $cv_output (@cv_output_keys) {
	push @main, $space4."if (curData->$cv_output\_connected) {";
	push @main, $space4."    if (curOutputs->$cv_output != prevOutputs->$cv_output) {";
	push @main, $space4."        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef(\"/cv_outputs/$cv_output\");";
	push @main, $space4."        WriteDebug(\"$cv_outputs{$cv_output}{ui_name}: %f\\n\", curOutputs->$cv_output);";
	push @main, $space4."        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->$cv_output);";
	push @main, $space4."        outDiff = true;";
	push @main, $space4.'    }';
	push @main, $space4.'}';
}
push @main, $space4.'if (outDiff) {'; 
push @main, $space4.'    // Swap Outputs';
push @main, $space4.'    outputs_t *swapOutputs = prevOutputs;';
push @main, $space4.'    prevOutputs = curOutputs;';
push @main, $space4.'    curOutputs = swapOutputs;';
push @main, $space4.'    // Initialize';
push @main, $space4.'    curOutputs->copy(prevOutputs);';
push @main, $space4.'}';

# Store pointers
push @main, '    // Store Data pointers';
push @main, '    myInstance->data_cur = curData;';
push @main, '    myInstance->data_prev = prevData;';
push @main, '    myInstance->outputs_cur = curOutputs;';
push @main, '    myInstance->outputs_prev = prevOutputs;';
push @main, '    // Store DSP pointers';
push @main, '    myInstance->dsp_cur = curDSP;';
push @main, '    myInstance->dsp_prev = prevDSP;';

push @main, '}';
push @main, '';

# write main.cpp

abort_check();

open (MYFILE, ">$main_cpp");
foreach my $line (@main) {
	print MYFILE $line."\n";
}
print MYFILE "\n";
close MYFILE;

# Create realtime controller
my @rtc = ();

push @rtc, "-- $project_name Main";
push @rtc, '-- Copyright 2017 Blamsoft, Inc.';
push @rtc, 'format_version = "1.0"';
push @rtc, '';

push @rtc, 'rtc_bindings = {';
#	{ source = "/custom_properties/instance", dest = "/global_rtc/init_instance" },
push @rtc, '}';
push @rtc, '';

push @rtc, 'global_rtc = {';
#	-- Function to create a new instance of the 45 if the sample rate changes
#	init_instance = function (source_property_path, new_value)
#		if new_value == nil then
#			instance = jbox.make_native_object_rw("Instance", {})
#			jbox.store_property("/custom_properties/instance", instance);
#		end
#	end,
push @rtc, '}';
push @rtc, '';

push @rtc, 'sample_rate_setup = {';
push @rtc, '	native = {';
push @rtc, '		22050,';
push @rtc, '		44100,';
push @rtc, '		48000,';
push @rtc, '		88200,';
push @rtc, '		96000,';
push @rtc, '		192000';
push @rtc, '	}';
push @rtc, '}';
push @rtc, '';

push @rtc, 'rt_input_setup = {';
push @rtc, '	notify = {';
push @rtc, '		"/environment/*",';
push @rtc, '		"/note_states/*",';
push @rtc, '		"/transport/play_pos",';
push @rtc, '		"/transport/tempo",';
push @rtc, '		"/transport/request_reset_audio",';
push @rtc, '		"/custom_properties/*",';
foreach my $audio_input (@audio_input_keys) {
	push @rtc, $space8."\"/audio_inputs/$audio_input/*\",";
}
foreach my $audio_output (@audio_output_keys) {
	push @rtc, $space8."\"/audio_outputs/$audio_output/*\",";
}
foreach my $cv_input (@cv_input_keys) {
	push @rtc, $space8."\"/cv_inputs/$cv_input/*\",";
}
foreach my $cv_output (@cv_output_keys) {
	push @rtc, $space8."\"/cv_outputs/$cv_output/*\",";
}
push @rtc, '	}';
push @rtc, '}';
push @rtc, '';

open (MYFILE, ">$realtime_controller_lua");
foreach my $line (@rtc) {
	print MYFILE $line."\n";
}
print MYFILE "\n";
close MYFILE;

# Scan dsp.cpp
sub scan_dsp {
	my @dsp_cpp = ();

	open (MYFILE, $dsp_cpp);
	while (<MYFILE>) {
		chomp;
		push @dsp_cpp, $_;
	}
	close MYFILE;

	my @dsp_h = ();

	open (MYFILE, $dsp_h);
	while (<MYFILE>) {
		chomp;
		push @dsp_h, $_;
	}
	close MYFILE;

	# Scan dsp.cpp for unfiltered properties

	my @filtered_properties = ();

	foreach my $cur_property (@property_keys) {
		unless ($properties{$cur_property}{iir}) {
			next;
		}
		push @filtered_properties, $cur_property;
	}

	my $line_num = 1;
	foreach my $line (@dsp_cpp) {
		foreach my $cur_property (@filtered_properties) {
			if ($line =~ /(->$cur_property\w*)/) {
				unless ($1 =~ /filtered/ or $1 =~ /value/) {
					$line =~ s/^\s*//;
					error("$cur_property used unfiltered at line $line_num: $line\n");
				}
			}
		}
		$line_num++;
	}

	# Scan for uninitialized variables

	my %class_variables = ();
	my $current_class = "";
	$scope = 0;

	foreach my $line (@dsp_h) {
		if ($line =~ /class (\w+)/ and $scope eq 0) {
			$current_class = $1;
		}
		elsif ($line =~ /struct (\w+)/ and $scope eq 0) {
			$current_class = "struct";
		}
		elsif ($scope eq 1) { 
			if ($line =~ /(\w+) \*const (\w+);/) {
				$class_variables{$current_class}{$2} = $1;
			}
			elsif ($line =~ /(\w+) \*(\w+);/) {
				$class_variables{$current_class}{$2} = $1;
			}
			elsif ($line =~ /(\w+) (\w+);/) {
				$class_variables{$current_class}{$2} = $1;
			}
			elsif ($line =~ /^\s*(\w+) (\w+),/) {
				my $type = $1;
				my @vars = ($line =~ /(\w+),/g);
				push @vars, ($line =~ /(\w+);/);
				foreach my $var (@vars) {
					$class_variables{$current_class}{$var} = $type;
				}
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

	my $constructor = false;
	$scope = 0;

	foreach my $line (@dsp_h) {
		if ($line =~ /class (\w+)/ and $scope eq 0) {
			$current_class = $1;
		}
		elsif (my @matches = ($line =~ /(\w+)\(/g) and $scope <= 1) {
			foreach (@matches) {
				if ($class_variables{$current_class}{$_}) {
					#print "Found: $_\n";
					delete $class_variables{$current_class}{$_};
				}
				elsif ($_ eq $current_class and $scope eq 1) {
					$constructor = true;
				}
				else {
					$constructor = false;
				}
			}
		}
		if (my @vars = ($line =~ /(\w+) =/g) and $constructor) {
			foreach my $var (@vars) {
				if ($class_variables{$current_class}{$var}) {
					delete $class_variables{$current_class}{$var};
				}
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

	foreach my $line (@dsp_cpp) {
		if ($line =~ /(\w+)::(\w+)/ and $scope eq 0) {
			if ($1 eq $2) {
				$current_class = $1;
				$constructor = true;
			}
			else {
				$constructor = false;
			}
		}
		if (my @matches = ($line =~ /(\w+)\(/g) and $scope eq 0) {
			foreach (@matches) {
				if ($class_variables{$current_class}{$_}) {
					#print "Found: $_\n";
					delete $class_variables{$current_class}{$_};
				}
			}
		}
		if (my @vars = ($line =~ /(\w+) =/g) and $constructor) {
			foreach my $var (@vars) {
				if ($class_variables{$current_class}{$var}) {
					delete $class_variables{$current_class}{$var};
				}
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

	my @classes = keys %class_variables;
	foreach my $class (@classes) {
		my @variables = keys %{$class_variables{$class}};
		if ($class ne "struct") {
			foreach my $variable (@variables) {
				error("$variable in $class was not initialized\n");
			}
		}
	}
}
