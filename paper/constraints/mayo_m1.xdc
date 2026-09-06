# M0-M1 arithmetic sanity target: 100 MHz.
create_clock -name mayo_clk -period 10.000 [get_ports clk]

# Model a simple registered subsystem boundary for out-of-context synthesis.
# One nanosecond is reserved at each side for surrounding logic/routing.
set_input_delay -clock mayo_clk 1.000 \
  [get_ports -filter {DIRECTION == IN && NAME != clk}]
set_output_delay -clock mayo_clk 1.000 [all_outputs]

# Give OOC timing analysis a concrete clock-buffer origin on this Spartan-7.
set_property HD.CLK_SRC BUFGCTRL_X0Y0 [get_ports clk]
