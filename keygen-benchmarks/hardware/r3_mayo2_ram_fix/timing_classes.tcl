# Diagnostic only: no timing exceptions or constraint modifications.
# Call report_timing_classes after opening the original routed DCP.
proc report_timing_classes {dest} {
    set regs [all_registers]
    set inputs [get_ports -filter {DIRECTION == IN && NAME != clk}]
    set outputs [all_outputs]
    foreach {label from to} [list internal $regs $regs input $inputs $regs output $regs $outputs] {
        foreach type {min max} {
            report_timing -delay_type $type -from $from -to $to -max_paths 20 -file [file join $dest ${label}_${type}.rpt]
        }
    }
    # Full timing including any direct input-to-output paths remains authoritative.
    report_timing_summary -delay_type min_max -report_unconstrained -file [file join $dest diagnostic_full_timing.rpt]
}
