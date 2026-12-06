# Standalone, clock-only OOC timing benchmark. Run in Vivado 2026.1.
# Usage (GUI): set argv {r1_baseline 100}; source /absolute/path/run_physical.tcl
# Extract these files directly into the existing kit's hardware directory.
# Only the selected core's source directory is read. No RTL is rewritten.
if {[llength $argv] != 2} {error "Usage: variant clock_MHz"}
lassign $argv variant mhz
if {$variant ni {r1_baseline r1_fast}} {error "Invalid Round-1 variant"}
if {![string is double -strict $mhz] || $mhz <= 0} {error "Invalid frequency"}
if {[llength [get_projects -quiet]] || [llength [get_designs -quiet]]} {
    error "Use a fresh Vivado session with no open project/design."
}
set root [file normalize [file dirname [info script]]]
set dest [file join $root physical_results ${variant}_${mhz}MHz]
if {[file exists $dest]} {error "Preserve/rename existing result directory: $dest"}
file mkdir $dest
set_param general.maxThreads 4
set part xc7k325tffg900-2
set period [expr {1000.0 / $mhz}]
set fast [expr {$variant eq "r1_fast" ? 1 : 0}]
set site BUFGCTRL_X0Y16

# Explicit clock constraint, with no external data ports to model.
# The actual BUFG is placed after synthesis. No false paths or input-delay
# relaxations; the source and sink registers are inside the timing boundary.
set xdc [file join $dest clock.xdc]
set f [open $xdc w]
puts $f [format {create_clock -name core_clk -period %.9f [get_ports clk]} $period]
close $f
set cfg [open [file join $dest configuration.txt] w]
puts $cfg "variant=$variant\npart=$part\nclock_MHz=$mhz\nclock_ns=$period\nVivado=[version -short]\nmode=clock-only out_of_context\nBUFG_LOC=$site\nwrapper=deterministic registered source and sink; not board timing"
close $cfg

read_verilog -sv [glob [file join $root $variant *.sv]]
read_verilog -sv [file join $root mayo_physical_harness.sv]
read_xdc $xdc
synth_design -top mayo_physical_harness -part $part -mode out_of_context -generic FAST=$fast

# Fail closed rather than benchmarking an empty or trimmed-away core.
# This is a sanity guard, not a substitute for reviewing hierarchical reports.
set core_cells [get_cells -hierarchical -quiet -filter {NAME =~ "*keygen_core/*"}]
set observers [get_cells -hierarchical -quiet -filter {NAME =~ "*capture_q_reg*"}]
if {[llength $core_cells] < 1000 || [llength $observers] < 100} {
    error "Core or observer registers unexpectedly trimmed; inspect synthesized netlist."
}
set buf [get_cells -quiet clk_buf]
if {[llength $buf] != 1 || [llength [get_sites -quiet $site]] != 1} {
    error "Required global clock buffer or location unavailable."
}
set_property LOC $site $buf
report_utilization -hierarchical -file [file join $dest synth_hierarchy.rpt]
write_checkpoint -force [file join $dest synth.dcp]

opt_design
place_design
route_design

# Save a checkpoint first, to avoid losing a completed implementation.
write_checkpoint -force [file join $dest route.dcp]
report_timing_summary -delay_type min_max -report_unconstrained -file [file join $dest timing.rpt]
report_timing -delay_type max -max_paths 30 -file [file join $dest setup_paths.rpt]
report_timing -delay_type min -max_paths 30 -file [file join $dest hold_paths.rpt]
report_utilization -file [file join $dest utilization.rpt]
report_utilization -hierarchical -file [file join $dest hierarchy.rpt]
report_route_status -file [file join $dest route_status.rpt]
report_drc -file [file join $dest drc.rpt]
check_timing -verbose -file [file join $dest check_timing.rpt]
report_clock_utilization -file [file join $dest clock_utilization.rpt]
set f [open [file join $dest routed_complete.txt] w]
puts $f "Route completed. Review all reports before claiming timing closure."
puts $f "BUFG location: [get_property LOC [get_cells clk_buf]]"
close $f
puts "Reports: $dest"
close_design
