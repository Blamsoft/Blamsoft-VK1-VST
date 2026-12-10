# Copyright 2016 Blamsoft, Inc.

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;

my $layout_h = "./VK-1 Viking Synthesizer/layout.h";
my $layout_txt = "./layout.txt";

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
my @layout = ();

open (MYFILE, $layout_txt);
while (<MYFILE>) {
	chomp;
	push @layout, $_;
}
close MYFILE;

my %controls = ();
my $control = "";
foreach my $line (@layout) {
	if ($line =~ /Region:\s*"(.*)"/) {
		$control = $1;
	}
	if ($line =~ /X:\s*(\d+)\s*\(/) {
		$controls{$control}{x} = int($1/2);
	}
	if ($line =~ /Y:\s*(\d+)\s*\(/) {
		$controls{$control}{y} = int($1/2);
	}
	if ($line =~ /Width:\s*(\d+)\s*\(/) {
		$controls{$control}{width} = int($1/2);
	}
	if ($line =~ /Height:\s*(\d+)\s*\(/) {
		$controls{$control}{height} = int($1/2);
	}
}

print "Generating...\n";

my $space4 = "    ";
my $space8 = "        ";
my $space12 = "            ";
my $space16 = "                ";
my $space20 = "                    ";

############################################### Layout h

open (MYFILE, $layout_h);
my $header_done = false;
my $generated_section = false;
my @layout_h_header = ();
my @layout_h_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @layout_h_header, $line;
	}
	elsif (!$generated_section) {
		push @layout_h_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @layout_h_generated = ();

foreach my $control (sort keys %controls) {
	my $control_uc = uc $control;
	$control_uc =~ s/ /_/g;
	$control_uc =~ s/^(\d)/_$1/;
	push @layout_h_generated, "#define $control_uc\_X $controls{$control}{x}";
	push @layout_h_generated, "#define $control_uc\_Y $controls{$control}{y}";
	push @layout_h_generated, "#define $control_uc\_W $controls{$control}{width}";
	push @layout_h_generated, "#define $control_uc\_H $controls{$control}{height}";
}

open (MYFILE, ">$layout_h");
print MYFILE @layout_h_header;
foreach my $line (@layout_h_generated) {
	print MYFILE $line."\n";
}
print MYFILE @layout_h_footer;
close MYFILE;
