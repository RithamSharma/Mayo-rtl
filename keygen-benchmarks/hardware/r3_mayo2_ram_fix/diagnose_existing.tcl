# Fresh Vivado session. set argv [list {/absolute/path/route.dcp}]
# source {/absolute/path/diagnose_existing.tcl}
if {[llength $argv] != 1} {error "Supply the exact path to the existing route.dcp"}
set root [file normalize [file dirname [info script]]]
set dcp [file normalize [lindex $argv 0]]
if {![file exists $dcp]} {error "Checkpoint not found: $dcp"}
open_checkpoint $dcp
source [file join $root timing_classes.tcl]
set dest [file join [file dirname $dcp] timing_diagnostics]
file mkdir $dest
report_timing_classes $dest
puts "Diagnostic reports: $dest"
