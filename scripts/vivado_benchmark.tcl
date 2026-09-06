if {$argc != 3} {
    puts "Usage: vivado_benchmark.tcl <repo-dir> <output-dir> <part>"
    exit 2
}

set repo_dir [file normalize [lindex $argv 0]]
set output_dir [file normalize [lindex $argv 1]]
set part [lindex $argv 2]
file mkdir $output_dir

set rtl_files [list \
    rtl/mayo_pkg.sv \
    rtl/mayo_params_pkg.sv \
    rtl/gf16_mul_masked.sv \
    rtl/aes128_encrypt.sv \
    rtl/aes128_ctr.sv \
    rtl/shake256_core.sv \
    rtl/mayo_bank_dma.sv \
    rtl/gf16_sample_solution.sv \
    rtl/gf16_matrix_transpose_pipelined.sv \
    rtl/mayo_emulsifier.sv \
    rtl/mayo_gf16_alu.sv \
    rtl/mayo_alu_block.sv \
    rtl/mayo_memory_wrapper.sv \
    rtl/mayo_memory_arbiter.sv \
    rtl/mayo_scheduler.sv \
    rtl/gf16_matrix_transpose.sv \
    rtl/mayo_figure1_core.sv]

foreach relative $rtl_files {
    read_verilog -sv [file join $repo_dir $relative]
}
read_xdc [file join $repo_dir scripts vivado_benchmark.xdc]

synth_design -top mayo_figure1_core -part $part -mode out_of_context \
    -flatten_hierarchy rebuilt
write_checkpoint -force [file join $output_dir post_synth.dcp]
report_utilization -file [file join $output_dir utilization_synth.rpt]

opt_design
place_design
phys_opt_design
route_design
write_checkpoint -force [file join $output_dir post_route.dcp]
report_utilization -file [file join $output_dir utilization_route.rpt]
report_timing_summary -delay_type min_max -max_paths 20 \
    -file [file join $output_dir timing_summary.rpt]
report_power -file [file join $output_dir power_vectorless.rpt]

set util [report_utilization -return_string]
set power [report_power -return_string]
set timing_paths [get_timing_paths -quiet -delay_type max -max_paths 1]
if {[llength $timing_paths] == 0} {
    error "No maximum-delay timing path was found"
}
set path [lindex $timing_paths 0]
set slack [get_property SLACK $path]
set requirement [get_property REQUIREMENT $path]
set critical_delay [expr {$requirement - $slack}]
set fmax_mhz [expr {1000.0 / $critical_delay}]

proc report_value {text label} {
    set escaped [regsub -all {([][(){}.*+?$^\\|])} $label {\\\1}]
    if {[regexp -line "^\\|[[:space:]]*$escaped[[:space:]]*\\|[[:space:]]*([0-9.]+)" $text -> value]} {
        return $value
    }
    return "NA"
}

set slice_luts [report_value $util "Slice LUTs"]
set slice_regs [report_value $util "Slice Registers"]
set bram_tiles [report_value $util "Block RAM Tile"]
set dsps [report_value $util "DSPs"]
set total_power [report_value $power "Total On-Chip Power (W)"]
set dynamic_power [report_value $power "Dynamic (W)"]
set static_power [report_value $power "Device Static (W)"]

set summary_path [file join $output_dir vivado_metrics.csv]
set fp [open $summary_path w]
puts $fp "metric,value,unit,method"
puts $fp "Vivado target,$part,part,Kintex-7 paper-class target"
puts $fp "Clock constraint,10.000,ns,create_clock"
puts $fp "Worst negative slack,$slack,ns,post-route timing"
puts $fp "Critical path delay,$critical_delay,ns,post-route timing"
puts $fp "Estimated maximum clock frequency,$fmax_mhz,MHz,1000 divided by critical path delay"
puts $fp "Slice LUTs,$slice_luts,count,post-route utilization"
puts $fp "Slice registers,$slice_regs,count,post-route utilization"
puts $fp "Block RAM tiles,$bram_tiles,count,post-route utilization"
puts $fp "DSP blocks,$dsps,count,post-route utilization"
puts $fp "Total on-chip power,$total_power,W,post-route vectorless estimate"
puts $fp "Dynamic power,$dynamic_power,W,post-route vectorless estimate"
puts $fp "Device static power,$static_power,W,post-route vectorless estimate"
close $fp

puts "MAYO_VIVADO_METRICS=$summary_path"
exit 0

