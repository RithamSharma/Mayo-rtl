`timescale 1ns/1ps
package mayo_params_pkg;
  // Profile 0 reproduces the parameter set printed in the attached 2023 paper.
  // Profiles 1..4 reproduce MAYO-C commit fa1a5fb (2026-09-04 checkout).
  localparam integer PROFILE_PAPER_MAYO1=0;
  localparam integer PROFILE_MAYO1=1,PROFILE_MAYO2=2,PROFILE_MAYO3=3,PROFILE_MAYO5=4;
  function automatic integer mayo_n(input integer p);
    case(p) 0:mayo_n=66;1:mayo_n=86;2:mayo_n=81;3:mayo_n=118;default:mayo_n=154;endcase
  endfunction
  function automatic integer mayo_m(input integer p);
    case(p) 0:mayo_m=64;1:mayo_m=78;2:mayo_m=64;3:mayo_m=108;default:mayo_m=142;endcase
  endfunction
  function automatic integer mayo_o(input integer p);
    case(p) 0:mayo_o=8;1:mayo_o=8;2:mayo_o=17;3:mayo_o=10;default:mayo_o=12;endcase
  endfunction
  function automatic integer mayo_k(input integer p);
    case(p) 0:mayo_k=9;1:mayo_k=10;2:mayo_k=4;3:mayo_k=11;default:mayo_k=12;endcase
  endfunction
  // Four nibbles {z^3,z^2,z^1,z^0} of f(z)-z^m.
  function automatic [15:0] mayo_f_tail(input integer p);
    case(p) 0:mayo_f_tail=16'h8208;1:mayo_f_tail=16'h0118;
      2:mayo_f_tail=16'h8208;3:mayo_f_tail=16'h7108;default:mayo_f_tail=16'h1804;endcase
  endfunction
endpackage
