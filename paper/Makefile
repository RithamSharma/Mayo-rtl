PYTHON ?= python3
PYTEST ?= pytest
IVERILOG ?= iverilog
VVP ?= vvp

.PHONY: check fast-check vector-check model-test round1-model-test rtl-test lint synth-yosys uart-keygen uart-sign uart-verify clean

check: fast-check round1-model-test

fast-check: vector-check model-test lint rtl-test

vector-check:
	bash scripts/verify_vectors.sh

model-test:
	PYTHONPATH=. $(PYTEST) -q tests

round1-model-test: | build
	bash scripts/run_round1_model_tests.sh

build:
	mkdir -p build

rtl-test:
	bash scripts/run_rtl_tests.sh

lint:
	bash scripts/lint.sh

synth-yosys:
	bash scripts/synthesis_sanity.sh

uart-keygen:
	bash scripts/run_uart_bitstream.sh 1

uart-sign:
	bash scripts/run_uart_bitstream.sh 2

uart-verify:
	bash scripts/run_uart_bitstream.sh 3

clean:
	rm -rf build .pytest_cache model/__pycache__ tests/__pycache__ reports
	rm -f vectors/round1_ref_*.bin
