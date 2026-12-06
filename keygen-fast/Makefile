.PHONY: test sweep bench vivado reference
test:
	bash scripts/regression.sh
sweep:
	bash scripts/sweep.sh
bench:
	python scripts/benchmark.py
vivado:
	vivado -mode batch -source scripts/vivado.tcl -tclargs fast
reference:
	bash scripts/reference.sh
