# Vivado 2026.1. Run in a fresh GUI session with no open design/project.
# This is the corrected R3 MAYO2 baseline, not an optimized R3 design.
set root [file normalize [file dirname [info script]]]
set dest [file join $root r3_mayo2_ram_fix_100MHz]
if {[file exists $dest]} {error "Results already exist: $dest; preserve them and choose a fresh directory."}
if {[llength [get_projects -quiet]] || [llength [get_designs -quiet]]} {error "Use a fresh Vivado session."}
file mkdir $dest
set_param general.maxThreads 4
set part xc7k325tffg900-2
foreach module {mayo_params_pkg aes128_encrypt shake256 aes128_mvec_stream mayo_coefficient_stream mayo_secret_expander mayo_p3_engine mayo_keygen} {
    read_verilog -sv [file join $root ${module}.sv]
}
# Same boundary constraints as the two submitted Round-1 runs.
set f [open [file join $dest core.xdc] w]
puts $f {create_clock -name core_clk -period 10.000000000 [get_ports clk]}
puts $f {set_input_delay -clock [get_clocks core_clk] -max 1.000 [get_ports -filter {DIRECTION == IN && NAME != clk}]}
puts $f {set_input_delay -clock [get_clocks core_clk] -min 0.000 [get_ports -filter {DIRECTION == IN && NAME != clk}]}
puts $f {set_output_delay -clock [get_clocks core_clk] -max 1.000 [all_outputs]}
puts $f {set_output_delay -clock [get_clocks core_clk] -min 0.000 [all_outputs]}
close $f
read_xdc [file join $dest core.xdc]
set f [open [file join $dest configuration.txt] w]
puts $f "variant=r3_mayo2_ram_fix\npart=$part\nclock_MHz=100\nclock_ns=10.0\nVivado=[version -short]\ntop=mayo_keygen\nmode=out_of_context\nI/O max=1ns min=0ns"
close $f
proc save_reports {dest stage} {
    report_utilization -file [file join $dest ${stage}_utilization.rpt]
    report_utilization -hierarchical -file [file join $dest ${stage}_hierarchy.rpt]
    report_timing_summary -delay_type min_max -report_unconstrained -file [file join $dest ${stage}_timing.rpt]
    write_checkpoint -force [file join $dest ${stage}.dcp]
}
synth_design -top mayo_keygen -part $part -mode out_of_context
save_reports $dest synth
# Verify memory mapping *before* implementation: RAMB18/36 are expected.
set f [open [file join $dest memory_cells.txt] w]
foreach c [get_cells -hier -filter {REF_NAME =~ RAMB36* || REF_NAME =~ RAMB18*}] {
    puts $f "[get_property NAME $c] [get_property REF_NAME $c]"
}
close $f
opt_design
place_design
save_reports $dest place
route_design
save_reports $dest route
report_route_status -file [file join $dest route_status.rpt]
report_drc -file [file join $dest drc.rpt]
report_timing -delay_type max -max_paths 20 -file [file join $dest setup_paths.rpt]
report_timing -delay_type min -max_paths 20 -file [file join $dest hold_paths.rpt]
report_power -file [file join $dest power_vectorless.rpt]
check_timing -verbose -file [file join $dest check_timing.rpt]
# Do not change timing constraints. Isolate path classes for diagnosis.
source [file join $root timing_classes.tcl]
report_timing_classes $dest
puts "Reports: $dest"
