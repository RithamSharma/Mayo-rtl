# Full implementation and bitstream generation for the Urbana demo.
set script_dir  [file dirname [file normalize [info script]]]
set project_dir [file normalize [file join $script_dir ..]]
set report_dir  [file join $project_dir reports urbana]
file mkdir $report_dir

set target_part xc7s50csga324-1
set top_module  urbana_mayo_demo

read_verilog -sv [file join $project_dir rtl gf16_mul.sv]
read_verilog -sv [file join $project_dir rtl gf16_vec_mac.sv]
read_verilog -sv [file join $project_dir rtl board urbana_mayo_demo.sv]
read_xdc [file join $project_dir constraints urbana_mayo_demo.xdc]

synth_design -top $top_module -part $target_part -flatten_hierarchy rebuilt
opt_design
place_design
phys_opt_design
route_design

report_drc -file [file join $report_dir drc.rpt]
report_utilization -hierarchical -file [file join $report_dir utilization.rpt]
report_timing_summary -delay_type max -max_paths 10 -report_unconstrained \
  -file [file join $report_dir timing_summary.rpt]
report_methodology -file [file join $report_dir methodology.rpt]
write_checkpoint -force [file join $report_dir urbana_mayo_demo_routed.dcp]

set worst_path [get_timing_paths -delay_type max -max_paths 1]
if {[llength $worst_path] == 0} {
  error "No constrained timing path was found after routing"
}
set worst_slack [get_property SLACK [lindex $worst_path 0]]
if {$worst_slack < 0.0} {
  error "Timing failed: worst slack is $worst_slack ns"
}

set bitstream_path [file join $report_dir urbana_mayo_demo.bit]
write_bitstream -force $bitstream_path
puts "MAYO_URBANA_WORST_SLACK_NS=$worst_slack"
puts "MAYO_URBANA_BITSTREAM=$bitstream_path"
puts "MAYO_URBANA_STATUS=PASS"

