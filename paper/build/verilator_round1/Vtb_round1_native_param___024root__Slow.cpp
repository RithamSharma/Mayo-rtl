// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_round1_native_param.h for the primary calling header

#include "Vtb_round1_native_param__pch.h"

void Vtb_round1_native_param___024root___ctor_var_reset(Vtb_round1_native_param___024root* vlSelf);

Vtb_round1_native_param___024root::Vtb_round1_native_param___024root(Vtb_round1_native_param__Syms* symsp, const char* namep)
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_round1_native_param___024root___ctor_var_reset(this);
}

void Vtb_round1_native_param___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_round1_native_param___024root::~Vtb_round1_native_param___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
