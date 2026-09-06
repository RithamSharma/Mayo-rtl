set matches [get_parts -quiet xc7k410t*]
if {[llength $matches] == 0} {
    puts "ERROR: No xc7k410t Kintex-7 part is installed."
    exit 2
}
foreach part $matches {
    puts "MAYO_VIVADO_PART=$part"
}
exit 0
