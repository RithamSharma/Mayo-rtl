package mayo_params_pkg;
  // MAYO Round-1 parameter sets used by the 2024 hardware paper.
  typedef enum int unsigned { MAYO_1=1, MAYO_2=2, MAYO_3=3, MAYO_5=5 } mayo_set_e;

  function automatic int unsigned mayo_n(input int unsigned p);
    case(p) MAYO_1:return 66; MAYO_2:return 78; MAYO_3:return 99; MAYO_5:return 133; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_m(input int unsigned p);
    case(p) MAYO_1,MAYO_2:return 64; MAYO_3:return 96; MAYO_5:return 128; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_o(input int unsigned p);
    case(p) MAYO_1:return 8; MAYO_2:return 18; MAYO_3:return 10; MAYO_5:return 12; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_k(input int unsigned p);
    case(p) MAYO_1:return 9; MAYO_2:return 4; MAYO_3:return 11; MAYO_5:return 12; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_pk_bytes(input int unsigned p);
    case(p) MAYO_1:return 1168; MAYO_2:return 5488; MAYO_3:return 2656; MAYO_5:return 5008; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_sk_bytes(input int unsigned p);
    case(p) MAYO_1,MAYO_2:return 24; MAYO_3:return 32; MAYO_5:return 40; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_sig_bytes(input int unsigned p);
    case(p) MAYO_1:return 321; MAYO_2:return 180; MAYO_3:return 577; MAYO_5:return 838; default:return 0; endcase
  endfunction
  // Coefficients {z^4,z^3,z^2,z^1,z^0}; coefficient zero is the low nibble.
  function automatic logic [19:0] mayo_f_tail(input int unsigned p);
    case(p) MAYO_1,MAYO_2:return 20'h08208; MAYO_3:return 20'h02022;
            MAYO_5:return 20'h24084; default:return '0; endcase
  endfunction
  function automatic int unsigned mayo_v(input int unsigned p); return mayo_n(p)-mayo_o(p); endfunction
  function automatic int unsigned mayo_m_bytes(input int unsigned p); return mayo_m(p)/2; endfunction
  function automatic int unsigned mayo_o_bytes(input int unsigned p);
    case(p) MAYO_1:return 232; MAYO_2:return 540; MAYO_3:return 445; MAYO_5:return 726; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_v_bytes(input int unsigned p); return (mayo_v(p)+1)/2; endfunction
  function automatic int unsigned mayo_r_bytes(input int unsigned p);
    case(p) MAYO_1,MAYO_2:return 36; MAYO_3:return 55; MAYO_5:return 72; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_p1_bytes(input int unsigned p);
    case(p) MAYO_1:return 54752; MAYO_2:return 58560; MAYO_3:return 192240; MAYO_5:return 472384; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_p2_bytes(input int unsigned p);
    case(p) MAYO_1:return 14848; MAYO_2:return 34560; MAYO_3:return 42720; MAYO_5:return 92928; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_p3_bytes(input int unsigned p);
    case(p) MAYO_1:return 1152; MAYO_2:return 5472; MAYO_3:return 2640; MAYO_5:return 4992; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_salt_bytes(input int unsigned p); return mayo_sk_bytes(p); endfunction
  function automatic int unsigned mayo_digest_bytes(input int unsigned p);
    case(p) MAYO_1,MAYO_2:return 32; MAYO_3:return 48; MAYO_5:return 64; default:return 0; endcase
  endfunction
  function automatic int unsigned mayo_pk_seed_bytes(input int unsigned p); return mayo_n(p)==0?0:16; endfunction
endpackage
