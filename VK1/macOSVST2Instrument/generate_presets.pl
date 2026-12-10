use strict;
use warnings;
use Cwd;
use File::Find;
use XML::Simple qw(:strict);
use Data::Dumper;

use constant true => 1;
use constant false => 0;

my $hdgui_lua = "./hdgui.lua";
my $cpp = "./VK-1 Viking Synthesizer/vstxsynth_programs.cpp";
my $bridge_mm = "./VK-1 Viking Synthesizer/bridge.mm";
my $presetlist_swift = "./VK-1 Viking Synthesizer/PresetList.swift";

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
		if ($line =~ /value_switch\s*=\s*"\/custom_properties\/(\w*)"/) {
			$value_switches{$1} = true;
			$cur_value_switch = $1;
		}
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
				$properties{$cur_property}{value_switch} = $cur_value_switch;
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
			if (!$properties{$cur_property}{data_to_gui}) {
                $properties{$cur_property}{c_type} = "int";
            }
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
		if ($line =~ /-- au_read_write\s*=\s*true/) {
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

my $space4 = "    ";
my $space8 = "        ";
my $space12 = "            ";
my $space16 = "                ";

print "Finding repatch files...\n";
############################################### AU Objective C

open (MYFILE, $cpp);
my $header_done = false;
my $generated_section = false;
my @cpp_header = ();
my @cpp_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE_PRESETS%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @cpp_header, $line;
	}
	elsif (!$generated_section) {
		push @cpp_footer, $line;
	}
	if ($line =~ /%GENERATE_PRESETS%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @cpp_generated = ();

# Preset List
push @cpp_generated, "// Preset Names";
push @cpp_generated, "bool VstXSynth::getProgramNameIndexed (VstInt32 category, VstInt32 index, char* text) {";
push @cpp_generated, "    if (index >= 0 && index < kNumPrograms) {";
push @cpp_generated, "        switch (index) {";
push @cpp_generated, "        case 0: vst_strncpy (text, \"Default\", kVstMaxProgNameLen); break;";
my $preset_num = 1;

sub preprocess {
    return sort @_;
}

find({preprocess => \&preprocess, wanted => \&generate_preset_list}, "../RackExtension/Resources/Public");

sub generate_preset_list {
	unless (/\.repatch/i) {
		return;
	}
	my $dir = $File::Find::dir;
	$dir =~ /\/([\w\s]+)$/;
	my $category = $1;
	$_ =~ /^([\w\s']+)\.repatch$/;
	my $name = $1;
	$category =~ s/ by eXode//;
	print "Generate preset list: $category - $name\n";
	push @cpp_generated, "        case $preset_num: vst_strncpy(text, \"$category - $name\", kVstMaxProgNameLen); break;";
	$preset_num++;
}

push @cpp_generated, "        }";
push @cpp_generated, "        return true;";
push @cpp_generated, "    }";
push @cpp_generated, "    return false;";
push @cpp_generated, "}";
push @cpp_generated, "";

# Presets
push @cpp_generated, "// Presets";
push @cpp_generated, "void VstXSynth::setProgramParameters(VstInt32 program) {";
push @cpp_generated, "    if (program < 0 || program >= kNumPrograms) return;";
push @cpp_generated, "    switch (program) {";

# Default
push @cpp_generated, "    case 0: {";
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
	#if ($properties{$cur_property}{data_to_gui}) {
	if (false) {
		my $data_to_gui = $properties{$cur_property}{data_to_gui};
		$data_to_gui =~ s/math\.//;
		my $default = $properties{$cur_property}{default};
		if ($default) {
            $data_to_gui =~ s/data_value/$default/;
        }
        else {
			$data_to_gui =~ s/data_value/0.0/;
		}
		push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, $properties{$cur_property}{default});";
	}

	if ($properties{$cur_property}{c_type} and $properties{$cur_property}{c_type} eq "int") {
		if ($properties{$cur_property}{max} or $properties{$cur_property}{min}) {
			my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
			push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, float($properties{$cur_property}{default} - $properties{$cur_property}{min})/$range);";
		}
		elsif (@{$properties{$cur_property}{ui_selector}}) {
			my $num_choices = @{$properties{$cur_property}{ui_selector}};
			if ($properties{$cur_property}{default}) {
				push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, float($properties{$cur_property}{default})/($num_choices-1));";
			}
			else {
				push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, 0.0);"
			}
		}
	}
	elsif ($properties{$cur_property}{default}) {
		push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, $properties{$cur_property}{default});";
	}
	else {
		push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, 0.0);";
	}
}
push @cpp_generated, "        break;";
push @cpp_generated, "    }";

$preset_num = 1;

find({preprocess => \&preprocess, wanted => \&generate_presets}, "../RackExtension/Resources/Public");

sub generate_presets {
	unless (/\.repatch/i) {
		return;
	}
	my $dir = $File::Find::dir;
	$dir =~ /\/([\w\s]+)$/;
	my $category = $1;
	$_ =~ /^([\w\s']+)\.repatch$/;
	my $name = $1;
	$category =~ s/ by eXode//;
	print "Generate preset: $category: $name\n";
	my $xml = XMLin($_, ForceArray => 1, KeyAttr => { Properties => 'deviceProductID', Object => 'name', Value => 'property' }, NormaliseSpace => 2);
	my $xml_properties = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value};

	# Adjust filter frequency modulation
	my $str;
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{three_frequency}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $three_frequency = $str;
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{mw_source}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $mw_source = $str;
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{mw_destination}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $mw_destination = $str;
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{mw_pgm_source}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $mw_pgm_source = $str;
	if (($mw_source == 2 or ($mw_source == 5 and $mw_pgm_source == 14)) and $mw_destination == 3 and $three_frequency == 0) {
		$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{mw_amount}->{content};
		$str =~ s/\s//g;
		$str =~ s/\v//g;
		my $mw_amount = $str;
		$xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{mw_amount}->{content} = 0.22*$mw_amount;
	}
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{on_source}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $on_source = $str;
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{on_destination}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $on_destination = $str;
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{on_pgm_source}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $on_pgm_source = $str;
	if (($on_source == 2 or ($on_source == 5 and $on_pgm_source == 14)) and $on_destination == 3 and $three_frequency == 0) {
		$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{on_amount}->{content};
		$str =~ s/\s//g;
		$str =~ s/\v//g;
		my $on_amount = $str;
		$xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{on_amount}->{content} = 0.22*$on_amount;
	}

	# Adjust resonance
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{resonance}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $resonance = $str;
	$xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{resonance}->{content} = 0.9*$resonance;

	# Adjust filter circuit
	$str = $xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{filter_circuit}->{content};
	$str =~ s/\s//g;
	$str =~ s/\v//g;
	my $circuit = $str;
	if ($circuit == 1) {
		$circuit = 0;
	}
	$xml->{Properties}->{'com.blamsoft.Viking'}->{Object}->{custom_properties}->{Value}{filter_circuit}->{content} = $circuit;	

	#print Dumper($properties);
	push @cpp_generated, "    case $preset_num: {";
	my $env_mod_found = false;
	for my $cur_property (sort keys %{$xml_properties}) {
		if ($cur_property eq "env_mod" or $cur_property eq "external_mix" or $cur_property eq "external_on") {
			next;
		}
		#print Dumper(${$xml_properties}{$cur_property});
		my $value = ${$xml_properties}{$cur_property}->{content};
		if ($cur_property eq "env_mod") {
			$env_mod_found = true;
        }
		if ($cur_property eq "mw_source") {
			if ($value > 4) {
				$value--;
            }     
        }
		if ($cur_property eq "on_source") {
			if ($value > 4) {
				$value--;
            }
        }
		if ($cur_property eq "mw_pgm_dest") {
			if ($value > 4) {
				$value--;
            }  
        }
		if ($cur_property eq "on_pgm_dest") {
			if ($value > 4) {
				$value--;
            }  
        }
		if ($cur_property eq "mw_pgm_shaping") {
			if ($value > 20) {
				$value--;
            }
			if ($value > 6) {
				$value -= 2;
            }
        }
		if ($cur_property eq "on_pgm_shaping") {
			if ($value > 20) {
				$value--;
            }
			if ($value > 6) {
				$value -= 2;
            }
        }
		my $uppercase_name = uc $cur_property;
		#if ($properties{$cur_property}{data_to_gui}) {
		if (false) {
			my $data_to_gui = $properties{$cur_property}{data_to_gui};
			$data_to_gui =~ s/math\.//;
			$data_to_gui =~ s/data_value/$value/;
			push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, $data_to_gui);";
		}
		else {
			if ($properties{$cur_property}{c_type} and $properties{$cur_property}{c_type} eq "int") {
				if ($properties{$cur_property}{max} or $properties{$cur_property}{min}) {
					my $range = $properties{$cur_property}{max} - $properties{$cur_property}{min};
					push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, float($value)/$range);";
				}
				elsif (@{$properties{$cur_property}{ui_selector}}) {
					my $num_choices = @{$properties{$cur_property}{ui_selector}};
					push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, float($value)/($num_choices-1));";
				}
			}
			elsif ($properties{$cur_property}{c_type} and $properties{$cur_property}{c_type} eq "bool") {
				if ($value eq "true") {
					push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, 1);";
				}
				else {
					push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, 0);";
				}
			}
			else {
				push @cpp_generated, $space8."setParameterWithEditorAutomated($uppercase_name, $value);";
			}
		}
	}
	#if (!$env_mod_found) {
    #    push @cpp_generated, $space8."if ([param.identifier isEqual: @\"env_mod\"]) { [param setValue:1]; }";
    #}
	push @cpp_generated, $space8."setParameterWithEditorAutomated(OSC2_FREQ_SEMITONES, 0.5);";
	push @cpp_generated, $space8."setParameterWithEditorAutomated(OSC3_FREQ_SEMITONES, 0.5);";
	push @cpp_generated, $space8."setParameterWithEditorAutomated(GLIDE_ON, 1.0);";
	push @cpp_generated, $space8."setParameterWithEditorAutomated(RESONANCE_COMPENSATION, 0.25);";
    
	push @cpp_generated, "        break;";
	push @cpp_generated, "    }";
	$preset_num++;
}
push @cpp_generated, "    }";
push @cpp_generated, "}";
push @cpp_generated, "";

push @cpp_generated, "const int kNumPrograms = $preset_num;";

open (MYFILE, ">$cpp");
print MYFILE @cpp_header;
foreach my $line (@cpp_generated) {
	print MYFILE $line."\n";
}
print MYFILE @cpp_footer;
close MYFILE;

open (MYFILE, $bridge_mm);
$header_done = false;
$generated_section = false;
my @bridge_mm_header = ();
my @bridge_mm_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE_PRESETS%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @bridge_mm_header, $line;
	}
	elsif (!$generated_section) {
		push @bridge_mm_footer, $line;
	}
	if ($line =~ /%GENERATE_PRESETS%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @bridge_mm_generated = ();

# Preset List
push @bridge_mm_generated, "// Preset Names";
push @bridge_mm_generated, "- (void) setPresetToGUIFromDSP: (int)preset {";
push @bridge_mm_generated, "    switch (preset) {";
push @bridge_mm_generated, "    case 0: self.currentPresetName = @\"Default\"; break;";
$preset_num = 1;

find({preprocess => \&preprocess, wanted => \&generate_bridge_preset_list}, "../RackExtension/Resources/Public");

sub generate_bridge_preset_list {
	unless (/\.repatch/i) {
		return;
	}
	my $dir = $File::Find::dir;
	$dir =~ /\/([\w\s]+)$/;
	my $category = $1;
	$_ =~ /^([\w\s']+)\.repatch$/;
	my $name = $1;
	$category =~ s/ by eXode//;
	print "Generate bridge preset list: $category - $name\n";
	push @bridge_mm_generated, "    case $preset_num: self.currentPresetName = @\"$category - $name\"; break;";
	$preset_num++;
}

push @bridge_mm_generated, "}";
push @bridge_mm_generated, "}";
push @bridge_mm_generated, "";

open (MYFILE, ">$bridge_mm");
print MYFILE @bridge_mm_header;
foreach my $line (@bridge_mm_generated) {
	print MYFILE $line."\n";
}
print MYFILE @bridge_mm_footer;
close MYFILE;

############################################### PresetList Swift

open (MYFILE, $presetlist_swift);
$header_done = false;
$generated_section = false;
my @presetlist_swift_header = ();
my @presetlist_swift_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE_PRESETS%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @presetlist_swift_header, $line;
	}
	elsif (!$generated_section) {
		push @presetlist_swift_footer, $line;
	}
	if ($line =~ /%GENERATE_PRESETS%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @presetlist_swift_generated = ();

# Preset List
my $cur_category = "";
$preset_num = 1;

find({preprocess => \&preprocess, wanted => \&generate_preset_menu}, "../RackExtension/Resources/Public");

sub generate_preset_menu {
	unless (/\.repatch/i) {
		return;
	}
	my $dir = $File::Find::dir;
	$dir =~ /\/([\w\s]+)$/;
	my $category = $1;
	my $sub_menu_name = $category;
	$sub_menu_name =~ s/ //g;
	if ($category ne $cur_category) {
		push @presetlist_swift_generated, "";
		push @presetlist_swift_generated, $space8."let $sub_menu_name"."MenuItem = NSMenuItem(title: \"$category\", action: nil, keyEquivalent: \"\")";
		push @presetlist_swift_generated, $space8."$sub_menu_name"."MenuItem.tag = 0";
		push @presetlist_swift_generated, $space8."$sub_menu_name"."MenuItem.target = self";
		push @presetlist_swift_generated, $space8."menu.addItem($sub_menu_name"."MenuItem)";
		push @presetlist_swift_generated, $space8."let $sub_menu_name"."Menu = NSMenu(title: \"$category\")";
		push @presetlist_swift_generated, $space8."menu.setSubmenu($sub_menu_name"."Menu, for:$sub_menu_name"."MenuItem)";
		push @presetlist_swift_generated, "";
		$cur_category = $category;
	}
	$_ =~ /^([\w\s']+)\.repatch$/;
	my $name = $1;
	$category =~ s/ by eXode//;
	print "Generate preset list: $category - $name\n";
	my $menu_item_name = $name;
	$menu_item_name =~ s/ //g;
	$menu_item_name =~ s/'//g;
	push @presetlist_swift_generated, $space8."let $sub_menu_name$menu_item_name"."MenuItem = NSMenuItem(title: \"$name\", action: #selector(presetListItemClicked(sender:)), keyEquivalent: \"\")";
	push @presetlist_swift_generated, $space8."$sub_menu_name$menu_item_name"."MenuItem.tag = $preset_num";
	push @presetlist_swift_generated, $space8."$sub_menu_name$menu_item_name"."MenuItem.target = self";
	push @presetlist_swift_generated, $space8."$sub_menu_name"."Menu.addItem($sub_menu_name$menu_item_name"."MenuItem);";
	$preset_num++;
}

open (MYFILE, ">$presetlist_swift");
print MYFILE @presetlist_swift_header;
foreach my $line (@presetlist_swift_generated) {
	print MYFILE $line."\n";
}
print MYFILE @presetlist_swift_footer;
close MYFILE;

