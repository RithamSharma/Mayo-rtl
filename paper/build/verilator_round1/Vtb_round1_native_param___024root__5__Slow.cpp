// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_round1_native_param.h for the primary calling header

#include "Vtb_round1_native_param__pch.h"

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_final(Vtb_round1_native_param___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_round1_native_param___024root___eval_final\n"); );
    Vtb_round1_native_param__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_settle(Vtb_round1_native_param___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_round1_native_param___024root___eval_settle\n"); );
    Vtb_round1_native_param__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_round1_native_param___024root___ctor_var_reset(Vtb_round1_native_param___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_round1_native_param___024root___ctor_var_reset\n"); );
    Vtb_round1_native_param__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_round1_native_param__DOT__seed.atDefault() = 0;
    vlSelf->tb_round1_native_param__DOT__randomizer.atDefault() = 0;
    vlSelf->tb_round1_native_param__DOT__message.atDefault() = 0;
    vlSelf->tb_round1_native_param__DOT__pk.atDefault() = 0;
    vlSelf->tb_round1_native_param__DOT__signature.atDefault() = 0;
    vlSelf->tb_round1_native_param__DOT__signed_message.atDefault() = 0;
    vlSelf->tb_round1_native_param__DOT__parameter_set = 0;
    vlSelf->tb_round1_native_param__DOT__ch = 0;
    vlSelf->__Vtask_mayo_keypair_from_seed__3__parameter_set = 0;
    vlSelf->__Vtask_mayo_keypair_from_seed__3__secret_seed.atDefault() = 0;
    vlSelf->__Vtask_mayo_keypair_from_seed__3__compact_pk.atDefault() = 0;
    vlSelf->__Vtask_mayo_keypair_from_seed__3__compact_sk.atDefault() = 0;
    vlSelf->__Vtask_mayo_keypair_from_seed__3__ok = 0;
    vlSelf->__Vtask_mayo_sign_with_randomizer__76__parameter_set = 0;
    vlSelf->__Vtask_mayo_sign_with_randomizer__76__message.atDefault() = 0;
    vlSelf->__Vtask_mayo_sign_with_randomizer__76__compact_sk.atDefault() = 0;
    vlSelf->__Vtask_mayo_sign_with_randomizer__76__randomizer.atDefault() = 0;
    vlSelf->__Vtask_mayo_sign_with_randomizer__76__signature.atDefault() = 0;
    vlSelf->__Vtask_mayo_sign_with_randomizer__76__ok = 0;
    vlSelf->__Vtask_mayo_verify__259__parameter_set = 0;
    vlSelf->__Vtask_mayo_verify__259__message.atDefault() = 0;
    vlSelf->__Vtask_mayo_verify__259__signature.atDefault() = 0;
    vlSelf->__Vtask_mayo_verify__259__compact_pk.atDefault() = 0;
    vlSelf->__Vtask_mayo_verify__259__valid = 0;
    vlSelf->__Vtask_mayo_verify__356__parameter_set = 0;
    vlSelf->__Vtask_mayo_verify__356__message.atDefault() = 0;
    vlSelf->__Vtask_mayo_verify__356__signature.atDefault() = 0;
    vlSelf->__Vtask_mayo_verify__356__compact_pk.atDefault() = 0;
    vlSelf->__Vtask_mayo_verify__356__valid = 0;
    vlSelf->__Vtask_mayo_open__453__parameter_set = 0;
    vlSelf->__Vtask_mayo_open__453__signed_message.atDefault() = 0;
    vlSelf->__Vtask_mayo_open__453__compact_pk.atDefault() = 0;
    vlSelf->__Vtask_mayo_open__453__message.atDefault() = 0;
    vlSelf->__Vtask_mayo_open__453__valid = 0;
}
