IVERILOG ?= iverilog
VVP ?= vvp
BUILD := build

RTL := \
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
	rtl/mayo_figure1_core.sv

.PHONY: all test test-crypto test-engines test-dma test-alu test-core lint benchmark benchmark-vivado official-reference paper-check paper-test paper-lint paper-synth clean

all: test

$(BUILD):
	mkdir -p $(BUILD)

test-alu: $(BUILD)
	$(IVERILOG) -g2012 -Wall -s tb_gf16_alu -o $(BUILD)/tb_gf16_alu.vvp $(RTL) tb/tb_gf16_alu.sv
	$(VVP) $(BUILD)/tb_gf16_alu.vvp

test-core: $(BUILD)
	$(IVERILOG) -g2012 -Wall -s tb_figure1_core -o $(BUILD)/tb_figure1_core.vvp $(RTL) tb/tb_figure1_core.sv
	$(VVP) $(BUILD)/tb_figure1_core.vvp

test-crypto: $(BUILD)
	$(IVERILOG) -g2012 -Wall -s tb_crypto_cores -o $(BUILD)/tb_crypto_cores.vvp $(RTL) tb/tb_crypto_cores.sv
	$(VVP) $(BUILD)/tb_crypto_cores.vvp

test-engines: $(BUILD)
	$(IVERILOG) -g2012 -Wall -s tb_datapath_engines -o $(BUILD)/tb_datapath_engines.vvp $(RTL) tb/tb_datapath_engines.sv
	$(VVP) $(BUILD)/tb_datapath_engines.vvp

test-dma: $(BUILD)
	$(IVERILOG) -g2012 -Wall -s tb_bank_dma -o $(BUILD)/tb_bank_dma.vvp $(RTL) tb/tb_bank_dma.sv
	$(VVP) $(BUILD)/tb_bank_dma.vvp

test: test-crypto test-engines test-dma test-alu test-core

lint: $(BUILD)
	$(IVERILOG) -g2012 -Wall -s mayo_figure1_core -o $(BUILD)/mayo_core.vvp $(RTL)

benchmark:
	bash scripts/generate_benchmark_report.sh

benchmark-vivado:
	bash scripts/run_vivado_benchmark.sh
	bash scripts/generate_benchmark_report.sh

official-reference:
	bash scripts/verify_official_reference.sh

paper-check:
	$(MAKE) -C paper check

paper-test:
	$(MAKE) -C paper rtl-test

paper-lint:
	$(MAKE) -C paper lint

paper-synth:
	$(MAKE) -C paper synth-yosys

clean:
	rm -f $(BUILD)/*.vvp
