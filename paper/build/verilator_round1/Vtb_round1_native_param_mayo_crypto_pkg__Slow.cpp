// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_round1_native_param.h for the primary calling header

#include "Vtb_round1_native_param__pch.h"

void Vtb_round1_native_param_mayo_crypto_pkg___ctor_var_reset(Vtb_round1_native_param_mayo_crypto_pkg* vlSelf);

Vtb_round1_native_param_mayo_crypto_pkg::Vtb_round1_native_param_mayo_crypto_pkg() = default;
Vtb_round1_native_param_mayo_crypto_pkg::~Vtb_round1_native_param_mayo_crypto_pkg() = default;

void Vtb_round1_native_param_mayo_crypto_pkg::ctor(Vtb_round1_native_param__Syms* symsp, const char* namep) {
    vlSymsp = symsp;
    vlNamep = strdup(Verilated::catName(vlSymsp->name(), namep));
    // Reset structure values
    Vtb_round1_native_param_mayo_crypto_pkg___ctor_var_reset(this);
}

void Vtb_round1_native_param_mayo_crypto_pkg::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

void Vtb_round1_native_param_mayo_crypto_pkg::dtor() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
