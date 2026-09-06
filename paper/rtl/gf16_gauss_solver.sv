`timescale 1ns/1ps

// Sequential GF(16) solver used by MAYO signing. The augmented matrix uses a
// dual-read distributed-RAM shape; this keeps row operations simple and avoids
// materializing the full matrix as individually addressed flip-flops.
module gf16_gauss_solver #(
  parameter int unsigned ROWS = 64,
  parameter int unsigned VARS = 72,
  parameter int unsigned ROW_W = $clog2(ROWS),
  parameter int unsigned COL_W = $clog2(VARS+1),
  parameter int unsigned VAR_W = $clog2(VARS)
) (
  input  logic             clk_i,
  input  logic             rst_ni,
  input  logic             matrix_we_i,
  input  logic [ROW_W-1:0] matrix_row_i,
  input  logic [COL_W-1:0] matrix_col_i,
  input  logic [3:0]       matrix_value_i,
  input  logic             randomizer_we_i,
  input  logic [VAR_W-1:0] randomizer_index_i,
  input  logic [3:0]       randomizer_value_i,
  input  logic             start_i,
  input  logic [VAR_W-1:0] solution_index_i,
  output logic [3:0]       solution_value_o,
  output logic             busy_o,
  output logic             done_o,
  output logic             success_o
);
  localparam int unsigned COLS = VARS + 1;
  localparam int unsigned DEPTH = ROWS * COLS;
  localparam int unsigned ADDR_W = $clog2(DEPTH);

  typedef enum logic [3:0] {
    S_IDLE, S_FIND, S_SWAP, S_NORMALIZE, S_ELIM_SETUP, S_ELIM,
    S_NEXT_PIVOT, S_BACK_SETUP, S_BACK_SCAN, S_BACK_UPDATE, S_FINISH
  } state_e;

  logic [3:0] solution [0:VARS-1];
  state_e state_q;
  integer pivot_row_q;
  integer pivot_col_q;
  integer search_row_q;
  integer selected_row_q;
  integer work_col_q;
  integer eliminate_row_q;
  integer back_row_q;
  integer back_col_q;
  integer back_upper_q;
  integer update_row_q;
  logic [3:0] pivot_inverse_q;
  logic [3:0] eliminate_factor_q;
  logic [3:0] back_u_q;
  logic back_finished_q;
  logic [2:0] mem_phase_q;
  logic [3:0] swap_pivot_q;
  logic [3:0] swap_selected_q;

  logic [ADDR_W-1:0] ram_a_addr_q;
  logic [ADDR_W-1:0] ram_b_addr_q;
  logic ram_a_we_q;
  logic [3:0] ram_a_wr_data_q;
  logic [3:0] ram_a_rd_data;
  logic [3:0] ram_b_rd_data;

  assign solution_value_o = solution[solution_index_i];

  function automatic logic [ADDR_W-1:0] matrix_addr(input integer row, input integer col);
    matrix_addr = row * COLS + col;
  endfunction

  function automatic logic [3:0] gf_mul(
    input logic [3:0] a,
    input logic [3:0] b
  );
    logic [7:0] p;
    integer i;
    begin
      p = 0;
      for (i = 0; i < 4; i = i + 1)
        if (b[i]) p = p ^ ({4'b0,a} << i);
      for (i = 7; i >= 4; i = i - 1)
        if (p[i]) begin
          p[i]=0; p[i-3]=p[i-3]^1'b1; p[i-4]=p[i-4]^1'b1;
        end
      gf_mul = p[3:0];
    end
  endfunction

  function automatic logic [3:0] gf_inverse(input logic [3:0] a);
    logic [3:0] a2;
    logic [3:0] a4;
    logic [3:0] a8;
    begin
      a2 = gf_mul(a,a);
      a4 = gf_mul(a2,a2);
      a8 = gf_mul(a4,a4);
      gf_inverse = gf_mul(a8,gf_mul(a4,a2));
    end
  endfunction

  mayo_matrix_ram #(
    .DEPTH(DEPTH),
    .ADDR_W(ADDR_W)
  ) u_matrix_ram (
    .clk_i(clk_i),
    .a_addr_i(ram_a_addr_q),
    .a_we_i(ram_a_we_q),
    .a_wr_data_i(ram_a_wr_data_q),
    .a_rd_data_o(ram_a_rd_data),
    .b_addr_i(ram_b_addr_q),
    .b_rd_data_o(ram_b_rd_data)
  );

  always_ff @(posedge clk_i) begin : p_solver
    logic [3:0] candidate_u;
    integer computed_upper;

    if (!rst_ni) begin
      state_q             <= S_IDLE;
      pivot_row_q         <= 0;
      pivot_col_q         <= 0;
      search_row_q        <= 0;
      selected_row_q      <= 0;
      work_col_q          <= 0;
      eliminate_row_q     <= 0;
      back_row_q          <= 0;
      back_col_q          <= 0;
      back_upper_q        <= 0;
      update_row_q        <= 0;
      pivot_inverse_q     <= 0;
      eliminate_factor_q  <= 0;
      back_u_q            <= 0;
      back_finished_q     <= 0;
      mem_phase_q         <= 0;
      swap_pivot_q        <= 0;
      swap_selected_q     <= 0;
      ram_a_addr_q        <= 0;
      ram_b_addr_q        <= 0;
      ram_a_we_q          <= 0;
      ram_a_wr_data_q     <= 0;
      busy_o              <= 0;
      done_o              <= 0;
      success_o           <= 0;
    end else begin
      done_o <= 1'b0;
      ram_a_we_q <= 1'b0;

      if (!busy_o) begin
        if (matrix_we_i) begin
          ram_a_addr_q <= matrix_addr(matrix_row_i, matrix_col_i);
          ram_a_wr_data_q <= matrix_value_i;
          ram_a_we_q <= 1'b1;
        end
        if (randomizer_we_i)
          solution[randomizer_index_i] <= randomizer_value_i;
      end

      case (state_q)
        S_IDLE: if (start_i) begin
          pivot_row_q <= 0;
          pivot_col_q <= 0;
          search_row_q <= 0;
          mem_phase_q <= 0;
          success_o <= 1'b0;
          busy_o <= 1'b1;
          state_q <= S_FIND;
        end

        S_FIND: begin
          if (pivot_row_q == ROWS) begin
            back_row_q <= ROWS-1;
            mem_phase_q <= 0;
            state_q <= S_BACK_SETUP;
          end else if (pivot_col_q == VARS) begin
            success_o <= 1'b0;
            state_q <= S_FINISH;
          end else if (mem_phase_q == 0) begin
            ram_a_addr_q <= matrix_addr(search_row_q, pivot_col_q);
            mem_phase_q <= 1;
          end else begin
            mem_phase_q <= 0;
            if (ram_a_rd_data != 0) begin
              selected_row_q  <= search_row_q;
              pivot_inverse_q <= gf_inverse(ram_a_rd_data);
              work_col_q      <= pivot_col_q;
              state_q         <= S_SWAP;
            end else if (search_row_q == ROWS-1) begin
              pivot_col_q  <= pivot_col_q + 1;
              search_row_q <= pivot_row_q;
            end else begin
              search_row_q <= search_row_q + 1;
            end
          end
        end

        S_SWAP: begin
          case (mem_phase_q)
            0: begin
              ram_a_addr_q <= matrix_addr(pivot_row_q, work_col_q);
              ram_b_addr_q <= matrix_addr(selected_row_q, work_col_q);
              mem_phase_q <= 1;
            end
            1: begin
              swap_pivot_q <= ram_a_rd_data;
              swap_selected_q <= ram_b_rd_data;
              mem_phase_q <= 2;
            end
            2: begin
              ram_a_addr_q <= matrix_addr(pivot_row_q, work_col_q);
              ram_a_wr_data_q <= swap_selected_q;
              ram_a_we_q <= 1'b1;
              mem_phase_q <= 3;
            end
            default: begin
              ram_a_addr_q <= matrix_addr(selected_row_q, work_col_q);
              ram_a_wr_data_q <= swap_pivot_q;
              ram_a_we_q <= 1'b1;
              mem_phase_q <= 0;
              if (work_col_q == COLS-1) begin
                work_col_q <= pivot_col_q;
                state_q <= S_NORMALIZE;
              end else begin
                work_col_q <= work_col_q + 1;
              end
            end
          endcase
        end

        S_NORMALIZE: begin
          if (mem_phase_q == 0) begin
            ram_a_addr_q <= matrix_addr(pivot_row_q, work_col_q);
            mem_phase_q <= 1;
          end else begin
            ram_a_addr_q <= matrix_addr(pivot_row_q, work_col_q);
            ram_a_wr_data_q <= gf_mul(ram_a_rd_data, pivot_inverse_q);
            ram_a_we_q <= 1'b1;
            mem_phase_q <= 0;
            if (work_col_q == COLS-1) begin
              eliminate_row_q <= pivot_row_q + 1;
              state_q <= S_ELIM_SETUP;
            end else begin
              work_col_q <= work_col_q + 1;
            end
          end
        end

        S_ELIM_SETUP: begin
          if (eliminate_row_q >= ROWS) begin
            state_q <= S_NEXT_PIVOT;
          end else if (mem_phase_q == 0) begin
            ram_a_addr_q <= matrix_addr(eliminate_row_q, pivot_col_q);
            mem_phase_q <= 1;
          end else begin
            eliminate_factor_q <= ram_a_rd_data;
            work_col_q <= pivot_col_q;
            mem_phase_q <= 0;
            state_q <= S_ELIM;
          end
        end

        S_ELIM: begin
          if (mem_phase_q == 0) begin
            ram_a_addr_q <= matrix_addr(eliminate_row_q, work_col_q);
            ram_b_addr_q <= matrix_addr(pivot_row_q, work_col_q);
            mem_phase_q <= 1;
          end else begin
            ram_a_addr_q <= matrix_addr(eliminate_row_q, work_col_q);
            ram_a_wr_data_q <= ram_a_rd_data ^ gf_mul(eliminate_factor_q, ram_b_rd_data);
            ram_a_we_q <= 1'b1;
            mem_phase_q <= 0;
            if (work_col_q == COLS-1) begin
              eliminate_row_q <= eliminate_row_q + 1;
              state_q <= S_ELIM_SETUP;
            end else begin
              work_col_q <= work_col_q + 1;
            end
          end
        end

        S_NEXT_PIVOT: begin
          pivot_row_q  <= pivot_row_q + 1;
          pivot_col_q  <= pivot_col_q + 1;
          search_row_q <= pivot_row_q + 1;
          mem_phase_q  <= 0;
          state_q      <= S_FIND;
        end

        S_BACK_SETUP: begin
          back_finished_q <= 1'b0;
          back_col_q <= back_row_q;
          computed_upper = back_row_q + (32 / (ROWS-back_row_q));
          if (computed_upper > VARS-1) computed_upper = VARS-1;
          back_upper_q <= computed_upper;
          mem_phase_q <= 0;
          state_q <= S_BACK_SCAN;
        end

        S_BACK_SCAN: begin
          if (mem_phase_q == 0) begin
            ram_a_addr_q <= matrix_addr(back_row_q, back_col_q);
            ram_b_addr_q <= matrix_addr(back_row_q, COLS-1);
            mem_phase_q <= 1;
          end else begin
            candidate_u = 0;
            if (!back_finished_q && ram_a_rd_data != 0) begin
              candidate_u = ram_b_rd_data;
              solution[back_col_q] <= solution[back_col_q] ^ ram_b_rd_data;
              back_finished_q <= 1'b1;
            end
            back_u_q <= candidate_u;
            update_row_q <= 0;
            mem_phase_q <= 0;
            if (back_row_q == 0) begin
              if (back_col_q == back_upper_q) begin
                success_o <= 1'b1;
                state_q <= S_FINISH;
              end else begin
                back_col_q <= back_col_q + 1;
              end
            end else begin
              state_q <= S_BACK_UPDATE;
            end
          end
        end

        S_BACK_UPDATE: begin
          if (mem_phase_q == 0) begin
            ram_a_addr_q <= matrix_addr(update_row_q, COLS-1);
            ram_b_addr_q <= matrix_addr(update_row_q, back_col_q);
            mem_phase_q <= 1;
          end else begin
            ram_a_addr_q <= matrix_addr(update_row_q, COLS-1);
            ram_a_wr_data_q <= ram_a_rd_data ^ gf_mul(back_u_q, ram_b_rd_data);
            ram_a_we_q <= 1'b1;
            mem_phase_q <= 0;
            if (update_row_q == back_row_q-1) begin
              if (back_col_q == back_upper_q) begin
                back_row_q <= back_row_q - 1;
                state_q <= S_BACK_SETUP;
              end else begin
                back_col_q <= back_col_q + 1;
                state_q <= S_BACK_SCAN;
              end
            end else begin
              update_row_q <= update_row_q + 1;
            end
          end
        end

        S_FINISH: begin
          busy_o <= 1'b0;
          done_o <= 1'b1;
          state_q <= S_IDLE;
        end

        default: begin
          state_q  <= S_IDLE;
          busy_o   <= 1'b0;
          done_o   <= 1'b1;
          success_o <= 1'b0;
        end
      endcase
    end
  end
endmodule
