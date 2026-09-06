set op [lindex $argv 0]
if {$op eq ""} { set op 3 }
set names [dict create 1 keygen 2 sign 3 verify]
set opname [dict get $names $op]
set script_dir [file dirname [file normalize [info script]]]
set project_dir [file normalize [file join $script_dir ..]]
set report_dir [file join $project_dir reports uart_$opname]
file mkdir $report_dir
foreach source {uart_rx.sv uart_tx.sv keccak_f1600.sv shake256_stream.sv aes128_encrypt.sv aes128_ctr_stream.sv mayo_matrix_ram.sv gf16_gauss_solver.sv mayo_vector_ram.sv mayo_keygen_core.sv mayo_sign_core.sv mayo_verify_core.sv} {
  read_verilog -sv [file join $project_dir rtl $source]
}
read_verilog -sv [file join $project_dir rtl board urbana_mayo_uart_top.sv]
read_xdc [file join $project_dir constraints urbana_mayo_uart.xdc]
synth_design -top urbana_mayo_uart_top -part xc7s50csga324-1 -generic OPERATION=$op -flatten_hierarchy rebuilt
report_utilization -hierarchical -file [file join $report_dir utilization_synth.rpt]
opt_design
place_design
phys_opt_design
route_design
report_utilization -hierarchical -file [file join $report_dir utilization.rpt]
report_timing_summary -delay_type max -max_paths 10 -report_unconstrained -file [file join $report_dir timing_summary.rpt]
report_drc -file [file join $report_dir drc.rpt]
write_checkpoint -force [file join $report_dir urbana_mayo_${opname}_routed.dcp]
write_bitstream -force [file join $report_dir urbana_mayo_${opname}.bit]
puts "MAYO_UART_OPERATION=$opname"
puts "MAYO_UART_STATUS=PASS"
