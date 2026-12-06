# Core-only timing constraint. No package pins are assigned: this is not a
# board-ready bitstream. The 192-bit seed bus is an internal SoC interface.
create_clock -name core_clk -period 10.000 [get_ports clk]
