// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtb_round1_native_param__pch.h"

Vtb_round1_native_param__Syms::Vtb_round1_native_param__Syms(VerilatedContext* contextp, const char* namep, Vtb_round1_native_param* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup top module instance
    , TOP{this, namep}
{
    // Check resources
    Verilated::stackCheck(49606);
    // Setup sub module instances
    TOP__mayo_crypto_pkg.ctor(this, "mayo_crypto_pkg");
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    TOP.__PVT__mayo_crypto_pkg = &TOP__mayo_crypto_pkg;
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    TOP__mayo_crypto_pkg.__Vconfigure(true);
    // Setup scopes
}

Vtb_round1_native_param__Syms::~Vtb_round1_native_param__Syms() {
    // Tear down scopes
    // Tear down sub module instances
    TOP__mayo_crypto_pkg.dtor();
}
