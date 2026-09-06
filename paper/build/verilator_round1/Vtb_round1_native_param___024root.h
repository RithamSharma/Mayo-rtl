// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_round1_native_param.h for the primary calling header

#ifndef VERILATED_VTB_ROUND1_NATIVE_PARAM___024ROOT_H_
#define VERILATED_VTB_ROUND1_NATIVE_PARAM___024ROOT_H_  // guard

#include "verilated.h"
class Vtb_round1_native_param_mayo_crypto_pkg;


class Vtb_round1_native_param__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_round1_native_param___024root final {
  public:
    // CELLS
    Vtb_round1_native_param_mayo_crypto_pkg* __PVT__mayo_crypto_pkg;

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ __Vtask_mayo_keypair_from_seed__3__ok;
    CData/*0:0*/ __Vtask_mayo_sign_with_randomizer__76__ok;
    CData/*0:0*/ __Vtask_mayo_verify__259__valid;
    CData/*0:0*/ __Vtask_mayo_verify__356__valid;
    CData/*0:0*/ __Vtask_mayo_open__453__valid;
    IData/*31:0*/ tb_round1_native_param__DOT__parameter_set;
    IData/*31:0*/ tb_round1_native_param__DOT__ch;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3__parameter_set;
    IData/*31:0*/ __Vtask_mayo_sign_with_randomizer__76__parameter_set;
    IData/*31:0*/ __Vtask_mayo_verify__259__parameter_set;
    IData/*31:0*/ __Vtask_mayo_verify__356__parameter_set;
    IData/*31:0*/ __Vtask_mayo_open__453__parameter_set;
    VlQueue<CData/*7:0*/> tb_round1_native_param__DOT__seed;
    VlQueue<CData/*7:0*/> tb_round1_native_param__DOT__randomizer;
    VlQueue<CData/*7:0*/> tb_round1_native_param__DOT__message;
    VlQueue<CData/*7:0*/> tb_round1_native_param__DOT__pk;
    VlQueue<CData/*7:0*/> tb_round1_native_param__DOT__signature;
    VlQueue<CData/*7:0*/> tb_round1_native_param__DOT__signed_message;
    VlQueue<CData/*7:0*/> __Vtask_mayo_keypair_from_seed__3__secret_seed;
    VlQueue<CData/*7:0*/> __Vtask_mayo_keypair_from_seed__3__compact_pk;
    VlQueue<CData/*7:0*/> __Vtask_mayo_keypair_from_seed__3__compact_sk;
    VlQueue<CData/*7:0*/> __Vtask_mayo_sign_with_randomizer__76__message;
    VlQueue<CData/*7:0*/> __Vtask_mayo_sign_with_randomizer__76__compact_sk;
    VlQueue<CData/*7:0*/> __Vtask_mayo_sign_with_randomizer__76__randomizer;
    VlQueue<CData/*7:0*/> __Vtask_mayo_sign_with_randomizer__76__signature;
    VlQueue<CData/*7:0*/> __Vtask_mayo_verify__259__message;
    VlQueue<CData/*7:0*/> __Vtask_mayo_verify__259__signature;
    VlQueue<CData/*7:0*/> __Vtask_mayo_verify__259__compact_pk;
    VlQueue<CData/*7:0*/> __Vtask_mayo_verify__356__message;
    VlQueue<CData/*7:0*/> __Vtask_mayo_verify__356__signature;
    VlQueue<CData/*7:0*/> __Vtask_mayo_verify__356__compact_pk;
    VlQueue<CData/*7:0*/> __Vtask_mayo_open__453__signed_message;
    VlQueue<CData/*7:0*/> __Vtask_mayo_open__453__compact_pk;
    VlQueue<CData/*7:0*/> __Vtask_mayo_open__453__message;
    std::string tb_round1_native_param__DOT__filename;
    std::string __Vtask_tb_round1_native_param__DOT__compare_file__75__path;
    std::string __Vtask_tb_round1_native_param__DOT__compare_file__258__path;

    // INTERNAL VARIABLES
    Vtb_round1_native_param__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_round1_native_param___024root(Vtb_round1_native_param__Syms* symsp, const char* namep);
    ~Vtb_round1_native_param___024root();
    VL_UNCOPYABLE(Vtb_round1_native_param___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
