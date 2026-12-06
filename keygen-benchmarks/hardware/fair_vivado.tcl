# Run in a fresh Vivado GUI Tcl console (or use batch mode).
# set argv {r1_fast 100}; source {/path/hardware/fair_vivado.tcl}
# Legal names: r1_baseline, r1_original_opt, r1_fast, r3_mayo2.
# Each run uses same part, OOC boundary, tool defaults, clock and I/O budgets.
if {[llength $argv] != 2} {error "Usage: variant clock_MHz"}
lassign $argv name mhz
if {$name ni {r1_baseline r1_original_opt r1_fast r3_mayo2}} {error "Invalid variant"}
if {![string is double -strict $mhz] || $mhz <= 0} {error "Invalid MHz"}
if {[llength [get_projects -quiet]] || [llength [get_designs -quiet]]} {error "Use a new Vivado session with no project or open design"}
set root [file normalize [file dirname [info script]]]
set part xc7k325tffg900-2
set period [expr {1000.0 / $mhz}]
set dest [file join $root vivado_results ${name}_${mhz}MHz]
if {[file exists $dest]} {error "Output already exists: $dest. Rename that directory to keep it before rerunning."}
file mkdir $dest
set_param general.maxThreads 4
# Fixed I/O delay of 1 ns on every non-clock input and output, relative to core_clk.
# Zero min is explicit. No false paths or multicycle exceptions.
set xdc [file join $dest core.xdc]
set f [open $xdc w]
puts $f [format {create_clock -name core_clk -period %.9f [get_ports clk]} $period]
puts $f {set_input_delay -clock [get_clocks core_clk] -max 1.000 [get_ports -filter {DIRECTION == IN && NAME != clk}]}
puts $f {set_input_delay -clock [get_clocks core_clk] -min 0.000 [get_ports -filter {DIRECTION == IN && NAME != clk}]}
puts $f {set_output_delay -clock [get_clocks core_clk] -max 1.000 [all_outputs]}
puts $f {set_output_delay -clock [get_clocks core_clk] -min 0.000 [all_outputs]}
close $f
# Read only the selected RTL; NEVER mix packages or top-levels across revisions.
if {$name in {r1_baseline r1_original_opt}} {
    set top mayo_keygen_top
    read_verilog -sv [glob [file join $root r1_baseline *.sv]]
    if {$name eq "r1_baseline"} {set generics {LANES=16 COLS=2 SHARED=0 FUSED=0 STREAM_ROWS=0 TRIANGULAR=0}} else {set generics {LANES=16 COLS=2 SHARED=1 FUSED=1 STREAM_ROWS=1 TRIANGULAR=1}}
} elseif {$name eq "r1_fast"} {
    set top mayo_keygen_fast_top
    read_verilog -sv [glob [file join $root r1_fast *.sv]]
    set generics {LANES=64 COLS=8 AES_CORES=2 AES_PIPELINED=1 SHARED_KEYS=1 TRIANGULAR=0 SHARED=1 FUSED=1 FIFO_DEPTH=4 COUNTERS=1 PREFETCH=0}
} else {
    set top mayo_keygen
    set generics {}
    foreach module {mayo_params_pkg aes128_encrypt shake256 aes128_mvec_stream mayo_coefficient_stream mayo_secret_expander mayo_p3_engine mayo_keygen} {
        read_verilog -sv [file join $root r3_mayo2 ${module}.sv]
    }
}
# Capture all settings, exact source identity is in hashes.sha256.
set f [open [file join $dest configuration.txt] w]
puts $f "variant=$name\npart=$part\nclock_MHz=$mhz\nclock_ns=$period\nVivado=[version -short]\ntop=$top\ngenerics=$generics\nmode=out_of_context\nI/O max=1ns min=0ns"
close $f
read_xdc $xdc
set opts [list -top $top -part $part -mode out_of_context]
if {[llength $generics]} {lappend opts -generic $generics}
proc save_reports {dest stage} {
    report_utilization -file [file join $dest ${stage}_utilization.rpt]
    report_utilization -hierarchical -file [file join $dest ${stage}_hierarchy.rpt]
    report_timing_summary -delay_type min_max -report_unconstrained -file [file join $dest ${stage}_timing.rpt]
    write_checkpoint -force [file join $dest ${stage}.dcp]
}
# Any command failure stops the run; incomplete runs must not be called routed.
synth_design {*}$opts
save_reports $dest synth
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
set f [open [file join $dest routed_complete.txt] w]
puts $f "Route command completed; inspect timing, DRC and route status before declaring PASS."
close $f
puts "Reports: $dest"
