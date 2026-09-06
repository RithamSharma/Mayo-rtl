`timescale 1ns/1ps

module tb_gf16_scalar;
  logic [3:0] a;
  logic [3:0] b;
  logic [3:0] product;
  logic [3:0] inverse;
  logic [3:0] expected_products [0:255];
  logic [3:0] expected_inverses [0:15];
  integer lhs;
  integer rhs;
  integer errors;

  gf16_mul dut_mul (.a(a), .b(b), .product(product));
  gf16_inv dut_inv (.a(a), .inverse(inverse));

  initial begin
    $readmemh("vectors/generated/scalar_mul.hex", expected_products);
    $readmemh("vectors/generated/scalar_inv.hex", expected_inverses);
    errors = 0;

    for (lhs = 0; lhs < 16; lhs = lhs + 1) begin
      a = lhs[3:0];
      #1;
      if (inverse !== expected_inverses[lhs]) begin
        $error("inverse mismatch a=%x got=%x expected=%x", a, inverse,
               expected_inverses[lhs]);
        errors = errors + 1;
      end
      for (rhs = 0; rhs < 16; rhs = rhs + 1) begin
        b = rhs[3:0];
        #1;
        if (product !== expected_products[16*lhs+rhs]) begin
          $error("multiply mismatch a=%x b=%x got=%x expected=%x", a, b,
                 product, expected_products[16*lhs+rhs]);
          errors = errors + 1;
        end
      end
    end

    if (errors != 0) begin
      $fatal(1, "scalar GF(16) test failed with %0d errors", errors);
    end
    $display("PASS: exhaustive scalar GF(16) multiplication and inversion");
    $finish;
  end
endmodule

