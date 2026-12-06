# Out-of-context benchmark: identical part, constraint and directives per variant.
# vivado -mode batch -source scripts/vivado.tcl -tclargs fast
# Optional positional args: name lanes cols cores pipelined sharedkeys tri fifo counters shared fused prefetch.
if {[llength $argv] > 12} {error "Too many args"}
set vals {fast 64 8 2 1 1 0 4 1 1 1 0}
for {set i 0} {$i < [llength $argv]} {incr i} {lset vals $i [lindex $argv $i]}
lassign $vals name lanes cols cores pipe sk tri fifo counters shared fused prefetch
if {$lanes ni {1 2 4 8 16 32 64} || $cols ni {1 2 4 8} || $cores ni {1 2}} {error "Invalid geometry"}
foreach x [list $pipe $sk $tri $counters $shared $fused $prefetch] {if {$x ni {0 1}} {error "Expected Boolean"}}
if {![string is integer -strict $fifo] || $fifo < 1} {error "FIFO depth"}
set root [file normalize [file join [file dirname [info script]] ..]]
set dest [file join $root reports vivado $name]
file mkdir $dest
set part xc7k325tffg900-2
set_param general.maxThreads 4
read_verilog -sv [glob $root/rtl/*.sv]
read_xdc $root/constraints/kc705.xdc
synth_design -top mayo_keygen_fast_top -part $part -mode out_of_context \
   -generic [list LANES=$lanes COLS=$cols AES_CORES=$cores AES_PIPELINED=$pipe SHARED_KEYS=$sk TRIANGULAR=$tri FIFO_DEPTH=$fifo COUNTERS=$counters SHARED=$shared FUSED=$fused PREFETCH=$prefetch]
proc stage_reports {dest stage} {
    report_utilization -file $dest/${stage}_utilization.rpt
    report_utilization -hierarchical -file $dest/${stage}_hierarchical.rpt
    report_timing_summary -delay_type min_max -file $dest/${stage}_timing.rpt
    write_checkpoint -force $dest/$stage.dcp
}
stage_reports $dest synth
opt_design
place_design
stage_reports $dest place
route_design
stage_reports $dest route
report_timing -delay_type max -max_paths 10 -file $dest/critical_paths.rpt
report_timing -delay_type min -max_paths 10 -file $dest/hold_paths.rpt
report_drc -file $dest/drc.rpt
report_power -file $dest/power.rpt
report_route_status -file $dest/route_status.rpt
# Extract utilization table values, not LUT primitive instance counts (which
# omit LUTRAM, and can differ from occupied LUT sites). Raw reports authoritative.
proc utilization_value {report label} {
    foreach line [split $report "\n"] {
        set fields [split $line |]
        if {[llength $fields] > 2 && [string trim [lindex $fields 1] " *"] eq $label} {
            set val [string map {, ""} [string trim [lindex $fields 2]]]
            if {[string is double -strict $val]} {return $val}
        }
    }
    return ""
}
set u [report_utilization -return_string]
set lut [utilization_value $u {Slice LUTs}]
set logic [utilization_value $u {LUT as Logic}]
set dist [utilization_value $u {LUT as Memory}]
set ff [utilization_value $u {Slice Registers}]
set b18 [llength [get_cells -hier -filter {REF_NAME =~ RAMB18*}]]
set b36 [llength [get_cells -hier -filter {REF_NAME =~ RAMB36*}]]
set dsp [llength [get_cells -hier -filter {REF_NAME =~ DSP48*}]]
set wp [get_timing_paths -max_paths 1 -delay_type max -from [get_clocks core_clk] -to [get_clocks core_clk]]
set hp [get_timing_paths -max_paths 1 -delay_type min -from [get_clocks core_clk] -to [get_clocks core_clk]]
set wns ""; set whs ""; set estimated_fmax ""
if {[llength $wp]} {
    set wns [get_property SLACK $wp]
    if {10.0-$wns>0} {set estimated_fmax [expr {1000.0/(10.0-$wns)}]}
}
if {[llength $hp]} {set whs [get_property SLACK $hp]}
set f [open $dest/metrics.csv w]
puts $f "variant,part,tool,clock_ns,lut,logic_lut,mem_lut,ff,bram18,bram36,dsp,wns_ns,whs_ns,fmax_est_mhz"
puts $f "$name,$part,[version -short],10,$lut,$logic,$dist,$ff,$b18,$b36,$dsp,$wns,$whs,$estimated_fmax"
close $f
# Timing summary contains TNS/THS, power report contains confidence. Fmax
# computed from slack is an estimate, not a frequency sweep or board test.
# Do not generate a bitstream: this core uses a wide internal seed interface.
