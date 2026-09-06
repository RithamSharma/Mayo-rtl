# Non-project Vivado synthesis for the milestone M1 vector MAC.
set script_dir  [file dirname [file normalize [info script]]]
set project_dir [file normalize [file join $script_dir ..]]
set report_dir  [file join $project_dir reports vivado]
file mkdir $report_dir

set target_part xc7s50csga324-1
set top_module  gf16_vec_mac

read_verilog -sv [file join $project_dir rtl gf16_mul.sv]
read_verilog -sv [file join $project_dir rtl gf16_vec_mac.sv]
read_xdc [file join $project_dir constraints mayo_m1.xdc]

synth_design -top $top_module -part $target_part -mode out_of_context \
  -flatten_hierarchy rebuilt

check_timing -verbose -file [file join $report_dir check_timing.rpt]
report_utilization -hierarchical -file [file join $report_dir utilization.rpt]
report_timing_summary -delay_type max -max_paths 10 -report_unconstrained \
  -file [file join $report_dir timing_summary.rpt]
report_methodology -file [file join $report_dir methodology.rpt]
write_checkpoint -force [file join $report_dir gf16_vec_mac_post_synth.dcp]

set timing_paths [get_timing_paths -delay_type max -max_paths 1]
if {[llength $timing_paths] > 0} {
  set worst_slack [get_property SLACK [lindex $timing_paths 0]]
  puts "MAYO_SYNTH_WORST_SLACK_NS=$worst_slack"
}
puts "MAYO_SYNTH_PART=$target_part"
puts "MAYO_SYNTH_TOP=$top_module"
puts "MAYO_SYNTH_STATUS=PASS"

