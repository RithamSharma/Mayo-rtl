// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTB_ROUND1_NATIVE_PARAM__SYMS_H_
#define VERILATED_VTB_ROUND1_NATIVE_PARAM__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtb_round1_native_param.h"

// INCLUDE MODULE CLASSES
#include "Vtb_round1_native_param___024root.h"
#include "Vtb_round1_native_param_mayo_crypto_pkg.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vtb_round1_native_param__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtb_round1_native_param* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtb_round1_native_param___024root TOP;
    Vtb_round1_native_param_mayo_crypto_pkg TOP__mayo_crypto_pkg;

    // CONSTRUCTORS
    Vtb_round1_native_param__Syms(VerilatedContext* contextp, const char* namep, Vtb_round1_native_param* modelp);
    ~Vtb_round1_native_param__Syms();

    // METHODS
    const char* name() const { return TOP.vlNamep; }
};

#endif  // guard
