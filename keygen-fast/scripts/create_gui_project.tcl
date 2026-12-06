# In an open Vivado GUI, Tcl Console:
# source {/absolute/path/mayo-keygen-fast/scripts/create_gui_project.tcl}
# Creates a normal RTL project for source inspection, behavioral sim, synth.
set root [file normalize [file join [file dirname [info script]] ..]]
set dir [file join $root vivado_gui]
if {[file exists [file join $dir MAYO1_Fast.xpr]]} {
    open_project [file join $dir MAYO1_Fast.xpr]
} else {
    create_project MAYO1_Fast $dir -part xc7k325tffg900-2
    set_property target_language Verilog [current_project]
    set_property simulator_language Mixed [current_project]
    add_files -norecurse [glob $root/rtl/*.sv]
    add_files -fileset constrs_1 -norecurse $root/constraints/kc705.xdc
    set_property top mayo_keygen_fast_top [get_filesets sources_1]
    add_files -fileset sim_1 -norecurse $root/verification/gui_kat_tb.sv
    set_property top gui_kat_tb [get_filesets sim_1]
    update_compile_order -fileset sources_1
    update_compile_order -fileset sim_1
}
# A normal project includes I/O pads. Use vivado.tcl OOC for core comparison.
