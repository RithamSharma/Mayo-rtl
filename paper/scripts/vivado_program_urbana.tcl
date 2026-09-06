# Program the first connected xc7s50 device through Vivado Hardware Manager.
set operation [lindex $argv 0]
if {$operation eq ""} { set operation verify }
set valid_ops {keygen sign verify}
if {[lsearch -exact $valid_ops $operation] < 0} {
  error "Usage: vivado_program_urbana.tcl keygen|sign|verify"
}
set script_dir  [file dirname [file normalize [info script]]]
set project_dir [file normalize [file join $script_dir ..]]
set bitstream   [file join $project_dir reports uart_$operation urbana_mayo_${operation}.bit]

if {![file exists $bitstream]} {
  error "Bitstream not found: run 'bash scripts/run_uart_bitstream.sh <1 keygen | 2 sign | 3 verify>' first"
}

open_hw_manager
connect_hw_server
open_hw_target
set candidates [get_hw_devices xc7s50*]
if {[llength $candidates] == 0} {
  close_hw_manager
  error "No xc7s50 device found. Connect and power the Urbana board, then retry."
}

set device [lindex $candidates 0]
current_hw_device $device
refresh_hw_device -update_hw_probes false $device
set_property PROGRAM.FILE $bitstream $device
program_hw_devices $device
refresh_hw_device -update_hw_probes false $device
puts "MAYO_URBANA_OPERATION=$operation"
puts "MAYO_URBANA_PROGRAMMED_DEVICE=$device"
puts "MAYO_URBANA_PROGRAM_STATUS=PASS"
close_hw_manager
