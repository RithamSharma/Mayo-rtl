// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_round1_native_param.h for the primary calling header

#ifndef VERILATED_VTB_ROUND1_NATIVE_PARAM_MAYO_CRYPTO_PKG_H_
#define VERILATED_VTB_ROUND1_NATIVE_PARAM_MAYO_CRYPTO_PKG_H_  // guard

#include "verilated.h"


class Vtb_round1_native_param__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_round1_native_param_mayo_crypto_pkg final {
  public:

    // DESIGN SPECIFIC STATE
    CData/*7:0*/ __Vconcswap_1_hf8a3a0fa__0;
    IData/*23:0*/ __Vconcswap_1_h2cad3e86__0;

    // INTERNAL VARIABLES
    Vtb_round1_native_param__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_round1_native_param_mayo_crypto_pkg();
    ~Vtb_round1_native_param_mayo_crypto_pkg();
    void ctor(Vtb_round1_native_param__Syms* symsp, const char* namep);
    void dtor();
    VL_UNCOPYABLE(Vtb_round1_native_param_mayo_crypto_pkg);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
