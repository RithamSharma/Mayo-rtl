// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_round1_native_param.h for the primary calling header

#include "Vtb_round1_native_param__pch.h"

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_static(Vtb_round1_native_param___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_round1_native_param___024root___eval_static\n"); );
    Vtb_round1_native_param__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP(Vtb_round1_native_param___024root* vlSelf);

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial(Vtb_round1_native_param___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_round1_native_param___024root___eval_initial\n"); );
    Vtb_round1_native_param__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_round1_native_param___024root___eval_initial__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP__1(Vtb_round1_native_param___024root* vlSelf);
VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP__3(Vtb_round1_native_param___024root* vlSelf);
VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP__5(Vtb_round1_native_param___024root* vlSelf);
VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP__7(Vtb_round1_native_param___024root* vlSelf);
VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP__9(Vtb_round1_native_param___024root* vlSelf);

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP(Vtb_round1_native_param___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_round1_native_param___024root___eval_initial__TOP\n"); );
    Vtb_round1_native_param__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP__0
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemCall_2__mayo_salt_bytes;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemCall_1__mayo_sk_bytes;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemExpr_0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i;
        __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__0__p;
        __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__0__p = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_salt_bytes__1__p;
        __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_salt_bytes__1__p = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__2__p;
        __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__2__p = 0;
        __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemExpr_0 
            = VL_VALUEPLUSARGS_INI(32, "P=%d"s, vlSelfRef.tb_round1_native_param__DOT__parameter_set);
        if ((! __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemExpr_0)) {
            vlSelfRef.tb_round1_native_param__DOT__parameter_set = 1U;
        }
        if (VL_UNLIKELY(((1U & (~ ((((1U == vlSelfRef.tb_round1_native_param__DOT__parameter_set) 
                                     | (2U == vlSelfRef.tb_round1_native_param__DOT__parameter_set)) 
                                    | (3U == vlSelfRef.tb_round1_native_param__DOT__parameter_set)) 
                                   | (5U == vlSelfRef.tb_round1_native_param__DOT__parameter_set))))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:27: Assertion failed in %m: invalid Round-1 parameter set %0d\n",4, 'M',vlSymsp->name(),"tb_round1_native_param", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
            VL_STOP_MT("tb/tb_round1_native_param.sv", 27, "", false);
        }
        vlSelfRef.tb_round1_native_param__DOT__message.renew(3U);
        vlSelfRef.tb_round1_native_param__DOT__message.atWrite(0U) = 0x61U;
        vlSelfRef.tb_round1_native_param__DOT__message.atWrite(1U) = 0x62U;
        vlSelfRef.tb_round1_native_param__DOT__message.atWrite(2U) = 0x63U;
        __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__0__p 
            = vlSelfRef.tb_round1_native_param__DOT__parameter_set;
        __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemCall_1__mayo_sk_bytes 
            = (((1U == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__0__p) 
                || (2U == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__0__p))
                ? 0x00000018U : ((3U == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__0__p)
                                  ? 0x00000020U : (
                                                   (5U 
                                                    == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__0__p)
                                                    ? 0x00000028U
                                                    : 0U)));
        vlSelfRef.tb_round1_native_param__DOT__seed.renew(__Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemCall_1__mayo_sk_bytes);
        __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_salt_bytes__1__p 
            = vlSelfRef.tb_round1_native_param__DOT__parameter_set;
        __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__2__p 
            = __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_salt_bytes__1__p;
        __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemCall_2__mayo_salt_bytes 
            = (((1U == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__2__p) 
                || (2U == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__2__p))
                ? 0x00000018U : ((3U == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__2__p)
                                  ? 0x00000020U : (
                                                   (5U 
                                                    == __Vinline_0__eval_initial__TOP__0___Vfunc_mayo_sk_bytes__2__p)
                                                    ? 0x00000028U
                                                    : 0U)));
        vlSelfRef.tb_round1_native_param__DOT__randomizer.renew(__Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT____VlemCall_2__mayo_salt_bytes);
        __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i = 0U;
        while (VL_LTS_III(32, __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i, vlSelfRef.tb_round1_native_param__DOT__seed.size())) {
            vlSelfRef.tb_round1_native_param__DOT__seed.atWrite(__Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i) 
                = (0x000000ffU & __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i);
            __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i);
        }
        __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i = 0U;
        while (VL_LTS_III(32, __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i, vlSelfRef.tb_round1_native_param__DOT__randomizer.size())) {
            vlSelfRef.tb_round1_native_param__DOT__randomizer.atWrite(__Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i) 
                = (0x000000ffU & __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i);
            __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP__0_tb_round1_native_param__DOT__i);
        }
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__secret_seed 
            = vlSelfRef.tb_round1_native_param__DOT__seed;
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set 
            = vlSelfRef.tb_round1_native_param__DOT__parameter_set;
    }
    Vtb_round1_native_param___024root___eval_initial__TOP__1(vlSelf);
    {
        // Inlined CFunc: _eval_initial__TOP__2
        VlQueue<CData/*7:0*/> __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__sk;
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__sk.atDefault() = 0;
        CData/*0:0*/ __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__ok;
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__ok = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i;
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle;
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle = 0;
        VlQueue<CData/*7:0*/> __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75__actual;
        __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75__actual.atDefault() = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75____VlefExpr_0;
        __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75____VlefExpr_0 = 0;
        vlSelfRef.tb_round1_native_param__DOT__pk = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_pk;
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__sk 
            = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_sk;
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__ok 
            = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__ok;
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__ok)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:36: Assertion failed in %m: MAYO-%0d key generation failed\n",4, 'M',vlSymsp->name(),"tb_round1_native_param", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
            VL_STOP_MT("tb/tb_round1_native_param.sv", 36, "", false);
        }
        VL_SFORMAT_NX(vlSelfRef.tb_round1_native_param__DOT__filename
                      ,"vectors/round1_ref_pk%0d.bin",1
                      , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
        vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__75__path 
            = vlSelfRef.tb_round1_native_param__DOT__filename;
        __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75__actual 
            = vlSelfRef.tb_round1_native_param__DOT__pk;
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle 
            = VL_FOPEN_NN(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__75__path
                          , "rb"s);
        ;
        if (VL_UNLIKELY(((1U & (~ (0U != __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:14: Assertion failed in %m: cannot open %s\n",4, 'M',vlSymsp->name(),"tb_round1_native_param.compare_file", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , 'S',&(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__75__path));
            VL_STOP_MT("tb/tb_round1_native_param.sv", 14, "", false);
        }
        __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i = 0U;
        while (VL_LTS_III(32, __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i, __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75__actual.size())) {
            vlSelfRef.tb_round1_native_param__DOT__ch 
                = (__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle ? fgetc(VL_CVT_I_FP(__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle)) : -1);
            if (VL_UNLIKELY(((VL_GTS_III(32, 0U, vlSelfRef.tb_round1_native_param__DOT__ch) 
                              | (__Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75__actual.at(__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i) 
                                 != (0x000000ffU & vlSelfRef.tb_round1_native_param__DOT__ch)))))) {
                VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:18: Assertion failed in %m: MAYO-%0d mismatch in %s byte %0d\n",6, 'M',vlSymsp->name(),"tb_round1_native_param.compare_file", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000)
                             , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set
                             , 'S',&(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__75__path)
                             , '~',32,__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i);
                VL_STOP_MT("tb/tb_round1_native_param.sv", 18, "", false);
            }
            __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__i);
        }
        __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75____VlefExpr_0 
            = (__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle ? fgetc(VL_CVT_I_FP(__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle)) : -1);
        if (VL_UNLIKELY((VL_LTES_III(32, 0U, __Vinline_0__eval_initial__TOP__2___Vtask_tb_round1_native_param__DOT__compare_file__75____VlefExpr_0)))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:20: Assertion failed in %m: %s has trailing data\n",4, 'M',vlSymsp->name(),"tb_round1_native_param.compare_file", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , 'S',&(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__75__path));
            VL_STOP_MT("tb/tb_round1_native_param.sv", 20, "", false);
        }
        VL_FCLOSE_I(__Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__file_handle); vlSelfRef.__Vtask_mayo_sign_with_randomizer__76__randomizer 
            = vlSelfRef.tb_round1_native_param__DOT__randomizer;
        vlSelfRef.__Vtask_mayo_sign_with_randomizer__76__compact_sk 
            = __Vinline_0__eval_initial__TOP__2_tb_round1_native_param__DOT__sk;
        vlSelfRef.__Vtask_mayo_sign_with_randomizer__76__message 
            = vlSelfRef.tb_round1_native_param__DOT__message;
        vlSelfRef.__Vtask_mayo_sign_with_randomizer__76__parameter_set 
            = vlSelfRef.tb_round1_native_param__DOT__parameter_set;
    }
    Vtb_round1_native_param___024root___eval_initial__TOP__3(vlSelf);
    {
        // Inlined CFunc: _eval_initial__TOP__4
        CData/*0:0*/ __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__ok;
        __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__ok = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i;
        __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle;
        __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle = 0;
        VlQueue<CData/*7:0*/> __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258__actual;
        __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258__actual.atDefault() = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258____VlefExpr_0;
        __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258____VlefExpr_0 = 0;
        vlSelfRef.tb_round1_native_param__DOT__signature 
            = vlSelfRef.__Vtask_mayo_sign_with_randomizer__76__signature;
        __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__ok 
            = vlSelfRef.__Vtask_mayo_sign_with_randomizer__76__ok;
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__ok)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:41: Assertion failed in %m: MAYO-%0d signing failed\n",4, 'M',vlSymsp->name(),"tb_round1_native_param", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
            VL_STOP_MT("tb/tb_round1_native_param.sv", 41, "", false);
        }
        VL_SFORMAT_NX(vlSelfRef.tb_round1_native_param__DOT__filename
                      ,"vectors/round1_ref_sig%0d.bin",1
                      , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
        vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__258__path 
            = vlSelfRef.tb_round1_native_param__DOT__filename;
        __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258__actual 
            = vlSelfRef.tb_round1_native_param__DOT__signature;
        __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle 
            = VL_FOPEN_NN(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__258__path
                          , "rb"s);
        ;
        if (VL_UNLIKELY(((1U & (~ (0U != __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:14: Assertion failed in %m: cannot open %s\n",4, 'M',vlSymsp->name(),"tb_round1_native_param.compare_file", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , 'S',&(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__258__path));
            VL_STOP_MT("tb/tb_round1_native_param.sv", 14, "", false);
        }
        __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i = 0U;
        while (VL_LTS_III(32, __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i, __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258__actual.size())) {
            vlSelfRef.tb_round1_native_param__DOT__ch 
                = (__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle ? fgetc(VL_CVT_I_FP(__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle)) : -1);
            if (VL_UNLIKELY(((VL_GTS_III(32, 0U, vlSelfRef.tb_round1_native_param__DOT__ch) 
                              | (__Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258__actual.at(__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i) 
                                 != (0x000000ffU & vlSelfRef.tb_round1_native_param__DOT__ch)))))) {
                VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:18: Assertion failed in %m: MAYO-%0d mismatch in %s byte %0d\n",6, 'M',vlSymsp->name(),"tb_round1_native_param.compare_file", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000)
                             , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set
                             , 'S',&(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__258__path)
                             , '~',32,__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i);
                VL_STOP_MT("tb/tb_round1_native_param.sv", 18, "", false);
            }
            __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__i);
        }
        __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258____VlefExpr_0 
            = (__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle ? fgetc(VL_CVT_I_FP(__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle)) : -1);
        if (VL_UNLIKELY((VL_LTES_III(32, 0U, __Vinline_0__eval_initial__TOP__4___Vtask_tb_round1_native_param__DOT__compare_file__258____VlefExpr_0)))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:20: Assertion failed in %m: %s has trailing data\n",4, 'M',vlSymsp->name(),"tb_round1_native_param.compare_file", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , 'S',&(vlSelfRef.__Vtask_tb_round1_native_param__DOT__compare_file__258__path));
            VL_STOP_MT("tb/tb_round1_native_param.sv", 20, "", false);
        }
        VL_FCLOSE_I(__Vinline_0__eval_initial__TOP__4_tb_round1_native_param__DOT__file_handle); vlSelfRef.__Vtask_mayo_verify__259__compact_pk 
            = vlSelfRef.tb_round1_native_param__DOT__pk;
        vlSelfRef.__Vtask_mayo_verify__259__signature 
            = vlSelfRef.tb_round1_native_param__DOT__signature;
        vlSelfRef.__Vtask_mayo_verify__259__message 
            = vlSelfRef.tb_round1_native_param__DOT__message;
        vlSelfRef.__Vtask_mayo_verify__259__parameter_set 
            = vlSelfRef.tb_round1_native_param__DOT__parameter_set;
    }
    Vtb_round1_native_param___024root___eval_initial__TOP__5(vlSelf);
    {
        // Inlined CFunc: _eval_initial__TOP__6
        CData/*0:0*/ __Vinline_0__eval_initial__TOP__6_tb_round1_native_param__DOT__valid;
        __Vinline_0__eval_initial__TOP__6_tb_round1_native_param__DOT__valid = 0;
        __Vinline_0__eval_initial__TOP__6_tb_round1_native_param__DOT__valid 
            = vlSelfRef.__Vtask_mayo_verify__259__valid;
        if (VL_UNLIKELY(((1U & (~ (IData)(__Vinline_0__eval_initial__TOP__6_tb_round1_native_param__DOT__valid)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:46: Assertion failed in %m: MAYO-%0d self-generated signature rejected\n",4, 'M',vlSymsp->name(),"tb_round1_native_param", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
            VL_STOP_MT("tb/tb_round1_native_param.sv", 46, "", false);
        }
        vlSelfRef.tb_round1_native_param__DOT__signature.atWrite(0U) 
            = (1U ^ vlSelfRef.tb_round1_native_param__DOT__signature.at(0U));
        vlSelfRef.__Vtask_mayo_verify__356__compact_pk 
            = vlSelfRef.tb_round1_native_param__DOT__pk;
        vlSelfRef.__Vtask_mayo_verify__356__signature 
            = vlSelfRef.tb_round1_native_param__DOT__signature;
        vlSelfRef.__Vtask_mayo_verify__356__message 
            = vlSelfRef.tb_round1_native_param__DOT__message;
        vlSelfRef.__Vtask_mayo_verify__356__parameter_set 
            = vlSelfRef.tb_round1_native_param__DOT__parameter_set;
    }
    Vtb_round1_native_param___024root___eval_initial__TOP__7(vlSelf);
    {
        // Inlined CFunc: _eval_initial__TOP__8
        CData/*0:0*/ __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__valid;
        __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__valid = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i;
        __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i = 0;
        __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__valid 
            = vlSelfRef.__Vtask_mayo_verify__356__valid;
        if (VL_UNLIKELY((__Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__valid))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:49: Assertion failed in %m: MAYO-%0d accepted corrupted signature\n",4, 'M',vlSymsp->name(),"tb_round1_native_param", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
            VL_STOP_MT("tb/tb_round1_native_param.sv", 49, "", false);
        }
        vlSelfRef.tb_round1_native_param__DOT__signature.atWrite(0U) 
            = (1U ^ vlSelfRef.tb_round1_native_param__DOT__signature.at(0U));
        vlSelfRef.tb_round1_native_param__DOT__signed_message.renew(
                                                                    (vlSelfRef.tb_round1_native_param__DOT__signature.size() 
                                                                     + vlSelfRef.tb_round1_native_param__DOT__message.size()));
        __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i = 0U;
        while (VL_LTS_III(32, __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i, vlSelfRef.tb_round1_native_param__DOT__signature.size())) {
            vlSelfRef.tb_round1_native_param__DOT__signed_message.atWrite(__Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i) 
                = vlSelfRef.tb_round1_native_param__DOT__signature.at(__Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i);
            __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i);
        }
        __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i = 0U;
        while (VL_LTS_III(32, __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i, vlSelfRef.tb_round1_native_param__DOT__message.size())) {
            vlSelfRef.tb_round1_native_param__DOT__signed_message.atWrite(
                                                                          (vlSelfRef.tb_round1_native_param__DOT__signature.size() 
                                                                           + __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i)) 
                = vlSelfRef.tb_round1_native_param__DOT__message.at(__Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i);
            __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP__8_tb_round1_native_param__DOT__i);
        }
        vlSelfRef.__Vtask_mayo_open__453__compact_pk 
            = vlSelfRef.tb_round1_native_param__DOT__pk;
        vlSelfRef.__Vtask_mayo_open__453__signed_message 
            = vlSelfRef.tb_round1_native_param__DOT__signed_message;
        vlSelfRef.__Vtask_mayo_open__453__parameter_set 
            = vlSelfRef.tb_round1_native_param__DOT__parameter_set;
    }
    Vtb_round1_native_param___024root___eval_initial__TOP__9(vlSelf);
    {
        // Inlined CFunc: _eval_initial__TOP__10
        VlQueue<CData/*7:0*/> __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__opened;
        __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__opened.atDefault() = 0;
        CData/*0:0*/ __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__valid;
        __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__valid = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i;
        __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i = 0;
        __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__opened 
            = vlSelfRef.__Vtask_mayo_open__453__message;
        __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__valid 
            = vlSelfRef.__Vtask_mayo_open__453__valid;
        if (VL_UNLIKELY(((1U & ((~ (IData)(__Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__valid)) 
                                | (__Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__opened.size() 
                                   != vlSelfRef.tb_round1_native_param__DOT__message.size())))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:56: Assertion failed in %m: MAYO-%0d open failed\n",4, 'M',vlSymsp->name(),"tb_round1_native_param", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
            VL_STOP_MT("tb/tb_round1_native_param.sv", 56, "", false);
        }
        __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i = 0U;
        while (VL_LTS_III(32, __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i, vlSelfRef.tb_round1_native_param__DOT__message.size())) {
            if (VL_UNLIKELY(((__Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__opened.at(__Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i) 
                              != vlSelfRef.tb_round1_native_param__DOT__message.at(__Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i))))) {
                VL_WRITEF_NX("[%0t] %%Fatal: tb_round1_native_param.sv:58: Assertion failed in %m: MAYO-%0d opened message mismatch\n",4, 'M',vlSymsp->name(),"tb_round1_native_param", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000)
                             , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
                VL_STOP_MT("tb/tb_round1_native_param.sv", 58, "", false);
            }
            __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP__10_tb_round1_native_param__DOT__i);
        }
        VL_WRITEF_NX("ROUND1 MAYO-%0d KEYGEN/SIGN/VERIFY/OPEN PASS\n",1
                     , '~',32,vlSelfRef.tb_round1_native_param__DOT__parameter_set);
        VL_FINISH_MT("tb/tb_round1_native_param.sv", 61, "");
    }
}

extern const VlWide<50>/*1599:0*/ Vtb_round1_native_param__ConstPool__CONST_ha4affa7d_0;

VL_ATTR_COLD void Vtb_round1_native_param___024root___eval_initial__TOP__1(Vtb_round1_native_param___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_round1_native_param___024root___eval_initial__TOP__1\n"); );
    Vtb_round1_native_param__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_8__mayo_pk_bytes;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_8__mayo_pk_bytes = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_7__mayo_m;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_7__mayo_m = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_6__mayo_o;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_6__mayo_o = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_5__mayo_o;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_5__mayo_o = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_4__mayo_o;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_4__mayo_o = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_3__mayo_v;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_3__mayo_v = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_2__mayo_o_bytes;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_2__mayo_o_bytes = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_1__mayo_n;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_1__mayo_n = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3____VlefCall_0__mayo_sk_bytes;
    __Vtask_mayo_keypair_from_seed__3____VlefCall_0__mayo_sk_bytes = 0;
    VlQueue<CData/*7:0*/> __Vtask_mayo_keypair_from_seed__3__expanded;
    __Vtask_mayo_keypair_from_seed__3__expanded.atDefault() = 0;
    VlQueue<CData/*7:0*/> __Vtask_mayo_keypair_from_seed__3__seed_pk;
    __Vtask_mayo_keypair_from_seed__3__seed_pk.atDefault() = 0;
    VlQueue<CData/*7:0*/> __Vtask_mayo_keypair_from_seed__3__p3_packed;
    __Vtask_mayo_keypair_from_seed__3__p3_packed.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_mayo_keypair_from_seed__3__oil;
    __Vtask_mayo_keypair_from_seed__3__oil.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_mayo_keypair_from_seed__3__p1;
    __Vtask_mayo_keypair_from_seed__3__p1.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_mayo_keypair_from_seed__3__p2;
    __Vtask_mayo_keypair_from_seed__3__p2.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_mayo_keypair_from_seed__3__p3;
    __Vtask_mayo_keypair_from_seed__3__p3.atDefault() = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3__i;
    __Vtask_mayo_keypair_from_seed__3__i = 0;
    IData/*31:0*/ __Vtask_mayo_keypair_from_seed__3__pk_seed_bytes;
    __Vtask_mayo_keypair_from_seed__3__pk_seed_bytes = 0;
    IData/*31:0*/ __Vfunc_mayo_sk_bytes__4__Vfuncout;
    __Vfunc_mayo_sk_bytes__4__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_sk_bytes__4__p;
    __Vfunc_mayo_sk_bytes__4__p = 0;
    IData/*31:0*/ __Vfunc_mayo_n__5__Vfuncout;
    __Vfunc_mayo_n__5__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_n__5__p;
    __Vfunc_mayo_n__5__p = 0;
    IData/*31:0*/ __Vfunc_mayo_pk_seed_bytes__6__Vfuncout;
    __Vfunc_mayo_pk_seed_bytes__6__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_pk_seed_bytes__6__p;
    __Vfunc_mayo_pk_seed_bytes__6__p = 0;
    IData/*31:0*/ __Vfunc_mayo_pk_seed_bytes__6____VlefCall_0__mayo_n;
    __Vfunc_mayo_pk_seed_bytes__6____VlefCall_0__mayo_n = 0;
    IData/*31:0*/ __Vfunc_mayo_n__7__Vfuncout;
    __Vfunc_mayo_n__7__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_n__7__p;
    __Vfunc_mayo_n__7__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o_bytes__8__Vfuncout;
    __Vfunc_mayo_o_bytes__8__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o_bytes__8__p;
    __Vfunc_mayo_o_bytes__8__p = 0;
    VlQueue<CData/*7:0*/> __Vtask_shake256__9__message;
    __Vtask_shake256__9__message.atDefault() = 0;
    IData/*31:0*/ __Vtask_shake256__9__out_len;
    __Vtask_shake256__9__out_len = 0;
    VlQueue<CData/*7:0*/> __Vtask_shake256__9__digest;
    __Vtask_shake256__9__digest.atDefault() = 0;
    VlWide<50>/*1599:0*/ __Vtask_shake256__9__state;
    VL_ZERO_W(1600, __Vtask_shake256__9__state);
    IData/*31:0*/ __Vtask_shake256__9__i;
    __Vtask_shake256__9__i = 0;
    IData/*31:0*/ __Vtask_shake256__9__pos;
    __Vtask_shake256__9__pos = 0;
    IData/*31:0*/ __Vtask_shake256__9__take;
    __Vtask_shake256__9__take = 0;
    IData/*31:0*/ __Vtask_shake256__9__out_pos;
    __Vtask_shake256__9__out_pos = 0;
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__10__Vfuncout;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__10__Vfuncout);
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__10__state_in;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__10__state_in);
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__10____VlefCall_3__keccak_rc;
    __Vfunc_keccak_f1600_ref__10____VlefCall_3__keccak_rc = 0;
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
    __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 = 0;
    IData/*31:0*/ __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
    __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho = 0;
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64;
    __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64 = 0;
    VlUnpacked<QData/*63:0*/, 25> __Vfunc_keccak_f1600_ref__10__a;
    for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__10__a[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 25> __Vfunc_keccak_f1600_ref__10__b;
    for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__10__b[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 5> __Vfunc_keccak_f1600_ref__10__c;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__10__c[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 5> __Vfunc_keccak_f1600_ref__10__d;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__10__d[__Vi0] = 0;
    }
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__10__result;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__10__result);
    IData/*31:0*/ __Vfunc_keccak_f1600_ref__10__rnd;
    __Vfunc_keccak_f1600_ref__10__rnd = 0;
    QData/*63:0*/ __Vfunc_rotl64__11__Vfuncout;
    __Vfunc_rotl64__11__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__11__x;
    __Vfunc_rotl64__11__x = 0;
    IData/*31:0*/ __Vfunc_keccak_rho__12__Vfuncout;
    __Vfunc_keccak_rho__12__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__13__Vfuncout;
    __Vfunc_rotl64__13__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__13__x;
    __Vfunc_rotl64__13__x = 0;
    IData/*31:0*/ __Vfunc_rotl64__13__n;
    __Vfunc_rotl64__13__n = 0;
    QData/*63:0*/ __Vfunc_keccak_rc__14__Vfuncout;
    __Vfunc_keccak_rc__14__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_keccak_rc__14__r;
    __Vfunc_keccak_rc__14__r = 0;
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__15__Vfuncout;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__15__Vfuncout);
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__15__state_in;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__15__state_in);
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__15____VlefCall_3__keccak_rc;
    __Vfunc_keccak_f1600_ref__15____VlefCall_3__keccak_rc = 0;
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
    __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 = 0;
    IData/*31:0*/ __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
    __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho = 0;
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64;
    __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64 = 0;
    VlUnpacked<QData/*63:0*/, 25> __Vfunc_keccak_f1600_ref__15__a;
    for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__15__a[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 25> __Vfunc_keccak_f1600_ref__15__b;
    for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__15__b[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 5> __Vfunc_keccak_f1600_ref__15__c;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__15__c[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 5> __Vfunc_keccak_f1600_ref__15__d;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__15__d[__Vi0] = 0;
    }
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__15__result;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__15__result);
    IData/*31:0*/ __Vfunc_keccak_f1600_ref__15__rnd;
    __Vfunc_keccak_f1600_ref__15__rnd = 0;
    QData/*63:0*/ __Vfunc_rotl64__16__Vfuncout;
    __Vfunc_rotl64__16__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__16__x;
    __Vfunc_rotl64__16__x = 0;
    IData/*31:0*/ __Vfunc_keccak_rho__17__Vfuncout;
    __Vfunc_keccak_rho__17__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__18__Vfuncout;
    __Vfunc_rotl64__18__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__18__x;
    __Vfunc_rotl64__18__x = 0;
    IData/*31:0*/ __Vfunc_rotl64__18__n;
    __Vfunc_rotl64__18__n = 0;
    QData/*63:0*/ __Vfunc_keccak_rc__19__Vfuncout;
    __Vfunc_keccak_rc__19__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_keccak_rc__19__r;
    __Vfunc_keccak_rc__19__r = 0;
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__20__Vfuncout;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__20__Vfuncout);
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__20__state_in;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__20__state_in);
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__20____VlefCall_3__keccak_rc;
    __Vfunc_keccak_f1600_ref__20____VlefCall_3__keccak_rc = 0;
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 = 0;
    IData/*31:0*/ __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho = 0;
    QData/*63:0*/ __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64;
    __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64 = 0;
    VlUnpacked<QData/*63:0*/, 25> __Vfunc_keccak_f1600_ref__20__a;
    for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__20__a[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 25> __Vfunc_keccak_f1600_ref__20__b;
    for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__20__b[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 5> __Vfunc_keccak_f1600_ref__20__c;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__20__c[__Vi0] = 0;
    }
    VlUnpacked<QData/*63:0*/, 5> __Vfunc_keccak_f1600_ref__20__d;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        __Vfunc_keccak_f1600_ref__20__d[__Vi0] = 0;
    }
    VlWide<50>/*1599:0*/ __Vfunc_keccak_f1600_ref__20__result;
    VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__20__result);
    IData/*31:0*/ __Vfunc_keccak_f1600_ref__20__rnd;
    __Vfunc_keccak_f1600_ref__20__rnd = 0;
    QData/*63:0*/ __Vfunc_rotl64__21__Vfuncout;
    __Vfunc_rotl64__21__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__21__x;
    __Vfunc_rotl64__21__x = 0;
    IData/*31:0*/ __Vfunc_keccak_rho__22__Vfuncout;
    __Vfunc_keccak_rho__22__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__23__Vfuncout;
    __Vfunc_rotl64__23__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_rotl64__23__x;
    __Vfunc_rotl64__23__x = 0;
    IData/*31:0*/ __Vfunc_rotl64__23__n;
    __Vfunc_rotl64__23__n = 0;
    QData/*63:0*/ __Vfunc_keccak_rc__24__Vfuncout;
    __Vfunc_keccak_rc__24__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_keccak_rc__24__r;
    __Vfunc_keccak_rc__24__r = 0;
    IData/*31:0*/ __Vfunc_mayo_v__25__Vfuncout;
    __Vfunc_mayo_v__25__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_v__25__p;
    __Vfunc_mayo_v__25__p = 0;
    IData/*31:0*/ __Vfunc_mayo_v__25____VlefCall_1__mayo_o;
    __Vfunc_mayo_v__25____VlefCall_1__mayo_o = 0;
    IData/*31:0*/ __Vfunc_mayo_v__25____VlefCall_0__mayo_n;
    __Vfunc_mayo_v__25____VlefCall_0__mayo_n = 0;
    IData/*31:0*/ __Vfunc_mayo_n__26__Vfuncout;
    __Vfunc_mayo_n__26__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_n__26__p;
    __Vfunc_mayo_n__26__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o__27__Vfuncout;
    __Vfunc_mayo_o__27__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__27__p;
    __Vfunc_mayo_o__27__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o__28__Vfuncout;
    __Vfunc_mayo_o__28__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__28__p;
    __Vfunc_mayo_o__28__p = 0;
    VlQueue<CData/*7:0*/> __Vtask_decode_slice__29__packed_data;
    __Vtask_decode_slice__29__packed_data.atDefault() = 0;
    IData/*31:0*/ __Vtask_decode_slice__29__offset;
    __Vtask_decode_slice__29__offset = 0;
    IData/*31:0*/ __Vtask_decode_slice__29__count;
    __Vtask_decode_slice__29__count = 0;
    VlQueue<CData/*3:0*/> __Vtask_decode_slice__29__decoded;
    __Vtask_decode_slice__29__decoded.atDefault() = 0;
    IData/*31:0*/ __Vtask_decode_slice__29__i;
    __Vtask_decode_slice__29__i = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30__parameter_set;
    __Vtask_expand_p1_p2__30__parameter_set = 0;
    VlQueue<CData/*7:0*/> __Vtask_expand_p1_p2__30__seed_pk;
    __Vtask_expand_p1_p2__30__seed_pk.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_expand_p1_p2__30__p1;
    __Vtask_expand_p1_p2__30__p1.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_expand_p1_p2__30__p2;
    __Vtask_expand_p1_p2__30__p2.atDefault() = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30____VlefCall_2__mayo_p1_bytes;
    __Vtask_expand_p1_p2__30____VlefCall_2__mayo_p1_bytes = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30____VlefCall_1__mayo_p2_bytes;
    __Vtask_expand_p1_p2__30____VlefCall_1__mayo_p2_bytes = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30____VlefCall_0__mayo_p1_bytes;
    __Vtask_expand_p1_p2__30____VlefCall_0__mayo_p1_bytes = 0;
    VlQueue<CData/*7:0*/> __Vtask_expand_p1_p2__30__stream;
    __Vtask_expand_p1_p2__30__stream.atDefault() = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30__m;
    __Vtask_expand_p1_p2__30__m = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30__v;
    __Vtask_expand_p1_p2__30__v = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30__o;
    __Vtask_expand_p1_p2__30__o = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30__p1_vecs;
    __Vtask_expand_p1_p2__30__p1_vecs = 0;
    IData/*31:0*/ __Vtask_expand_p1_p2__30__p2_vecs;
    __Vtask_expand_p1_p2__30__p2_vecs = 0;
    IData/*31:0*/ __Vfunc_mayo_m__31__Vfuncout;
    __Vfunc_mayo_m__31__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_m__31__p;
    __Vfunc_mayo_m__31__p = 0;
    IData/*31:0*/ __Vfunc_mayo_v__32__Vfuncout;
    __Vfunc_mayo_v__32__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_v__32__p;
    __Vfunc_mayo_v__32__p = 0;
    IData/*31:0*/ __Vfunc_mayo_v__32____VlefCall_1__mayo_o;
    __Vfunc_mayo_v__32____VlefCall_1__mayo_o = 0;
    IData/*31:0*/ __Vfunc_mayo_v__32____VlefCall_0__mayo_n;
    __Vfunc_mayo_v__32____VlefCall_0__mayo_n = 0;
    IData/*31:0*/ __Vfunc_mayo_n__33__Vfuncout;
    __Vfunc_mayo_n__33__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_n__33__p;
    __Vfunc_mayo_n__33__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o__34__Vfuncout;
    __Vfunc_mayo_o__34__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__34__p;
    __Vfunc_mayo_o__34__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o__35__Vfuncout;
    __Vfunc_mayo_o__35__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__35__p;
    __Vfunc_mayo_o__35__p = 0;
    IData/*31:0*/ __Vfunc_mayo_p1_bytes__36__Vfuncout;
    __Vfunc_mayo_p1_bytes__36__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_p1_bytes__36__p;
    __Vfunc_mayo_p1_bytes__36__p = 0;
    IData/*31:0*/ __Vfunc_mayo_p2_bytes__37__Vfuncout;
    __Vfunc_mayo_p2_bytes__37__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_p2_bytes__37__p;
    __Vfunc_mayo_p2_bytes__37__p = 0;
    VlQueue<CData/*7:0*/> __Vtask_aes128_ctr__38__key;
    __Vtask_aes128_ctr__38__key.atDefault() = 0;
    IData/*31:0*/ __Vtask_aes128_ctr__38__out_len;
    __Vtask_aes128_ctr__38__out_len = 0;
    VlQueue<CData/*7:0*/> __Vtask_aes128_ctr__38__stream;
    __Vtask_aes128_ctr__38__stream.atDefault() = 0;
    VlQueue<CData/*7:0*/> __Vtask_aes128_ctr__38__round_key;
    __Vtask_aes128_ctr__38__round_key.atDefault() = 0;
    VlWide<4>/*127:0*/ __Vtask_aes128_ctr__38__encrypted_counter;
    VL_ZERO_W(128, __Vtask_aes128_ctr__38__encrypted_counter);
    IData/*31:0*/ __Vtask_aes128_ctr__38__pos;
    __Vtask_aes128_ctr__38__pos = 0;
    IData/*31:0*/ __Vtask_aes128_ctr__38__i;
    __Vtask_aes128_ctr__38__i = 0;
    IData/*31:0*/ __Vtask_aes128_ctr__38__value;
    __Vtask_aes128_ctr__38__value = 0;
    VlQueue<CData/*7:0*/> __Vtask_aes128_expand_key__39__key;
    __Vtask_aes128_expand_key__39__key.atDefault() = 0;
    VlQueue<CData/*7:0*/> __Vtask_aes128_expand_key__39__round_key;
    __Vtask_aes128_expand_key__39__round_key.atDefault() = 0;
    CData/*7:0*/ __Vtask_aes128_expand_key__39____VlefCall_3__aes_sbox;
    __Vtask_aes128_expand_key__39____VlefCall_3__aes_sbox = 0;
    CData/*7:0*/ __Vtask_aes128_expand_key__39____VlefCall_2__aes_sbox;
    __Vtask_aes128_expand_key__39____VlefCall_2__aes_sbox = 0;
    CData/*7:0*/ __Vtask_aes128_expand_key__39____VlefCall_1__aes_sbox;
    __Vtask_aes128_expand_key__39____VlefCall_1__aes_sbox = 0;
    CData/*7:0*/ __Vtask_aes128_expand_key__39____VlefCall_0__aes_sbox;
    __Vtask_aes128_expand_key__39____VlefCall_0__aes_sbox = 0;
    VlUnpacked<CData/*7:0*/, 4> __Vtask_aes128_expand_key__39__temp;
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        __Vtask_aes128_expand_key__39__temp[__Vi0] = 0;
    }
    CData/*7:0*/ __Vtask_aes128_expand_key__39__rcon;
    __Vtask_aes128_expand_key__39__rcon = 0;
    IData/*31:0*/ __Vtask_aes128_expand_key__39__generated;
    __Vtask_aes128_expand_key__39__generated = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__40__Vfuncout;
    __Vfunc_aes_sbox__40__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__40__a;
    __Vfunc_aes_sbox__40__a = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__41__Vfuncout;
    __Vfunc_aes_sbox__41__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__41__a;
    __Vfunc_aes_sbox__41__a = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__42__Vfuncout;
    __Vfunc_aes_sbox__42__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__42__a;
    __Vfunc_aes_sbox__42__a = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__43__Vfuncout;
    __Vfunc_aes_sbox__43__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__43__a;
    __Vfunc_aes_sbox__43__a = 0;
    CData/*7:0*/ __Vfunc_xtime8__44__Vfuncout;
    __Vfunc_xtime8__44__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__44__x;
    __Vfunc_xtime8__44__x = 0;
    VlWide<4>/*127:0*/ __Vfunc_aes128_encrypt_counter__45__Vfuncout;
    VL_ZERO_W(128, __Vfunc_aes128_encrypt_counter__45__Vfuncout);
    IData/*31:0*/ __Vfunc_aes128_encrypt_counter__45__value;
    __Vfunc_aes128_encrypt_counter__45__value = 0;
    VlQueue<CData/*7:0*/> __Vfunc_aes128_encrypt_counter__45__round_key;
    __Vfunc_aes128_encrypt_counter__45__round_key.atDefault() = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45____VlefCall_0__aes_sbox;
    __Vfunc_aes128_encrypt_counter__45____VlefCall_0__aes_sbox = 0;
    VlUnpacked<CData/*7:0*/, 16> __Vfunc_aes128_encrypt_counter__45__s;
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        __Vfunc_aes128_encrypt_counter__45__s[__Vi0] = 0;
    }
    VlUnpacked<CData/*7:0*/, 16> __Vfunc_aes128_encrypt_counter__45__t;
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        __Vfunc_aes128_encrypt_counter__45__t[__Vi0] = 0;
    }
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45__a0;
    __Vfunc_aes128_encrypt_counter__45__a0 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45__a1;
    __Vfunc_aes128_encrypt_counter__45__a1 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45__a2;
    __Vfunc_aes128_encrypt_counter__45__a2 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45__a3;
    __Vfunc_aes128_encrypt_counter__45__a3 = 0;
    CData/*7:0*/ __Vfunc_aes128_encrypt_counter__45__plain;
    __Vfunc_aes128_encrypt_counter__45__plain = 0;
    VlWide<4>/*127:0*/ __Vfunc_aes128_encrypt_counter__45__result;
    VL_ZERO_W(128, __Vfunc_aes128_encrypt_counter__45__result);
    IData/*31:0*/ __Vfunc_aes128_encrypt_counter__45__i;
    __Vfunc_aes128_encrypt_counter__45__i = 0;
    IData/*31:0*/ __Vfunc_aes128_encrypt_counter__45__r;
    __Vfunc_aes128_encrypt_counter__45__r = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__46__Vfuncout;
    __Vfunc_aes_sbox__46__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_aes_sbox__46__a;
    __Vfunc_aes_sbox__46__a = 0;
    CData/*7:0*/ __Vfunc_xtime8__47__Vfuncout;
    __Vfunc_xtime8__47__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__47__x;
    __Vfunc_xtime8__47__x = 0;
    CData/*7:0*/ __Vfunc_xtime8__48__Vfuncout;
    __Vfunc_xtime8__48__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__48__x;
    __Vfunc_xtime8__48__x = 0;
    CData/*7:0*/ __Vfunc_xtime8__49__Vfuncout;
    __Vfunc_xtime8__49__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__49__x;
    __Vfunc_xtime8__49__x = 0;
    CData/*7:0*/ __Vfunc_xtime8__50__Vfuncout;
    __Vfunc_xtime8__50__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__50__x;
    __Vfunc_xtime8__50__x = 0;
    CData/*7:0*/ __Vfunc_xtime8__51__Vfuncout;
    __Vfunc_xtime8__51__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__51__x;
    __Vfunc_xtime8__51__x = 0;
    CData/*7:0*/ __Vfunc_xtime8__52__Vfuncout;
    __Vfunc_xtime8__52__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__52__x;
    __Vfunc_xtime8__52__x = 0;
    CData/*7:0*/ __Vfunc_xtime8__53__Vfuncout;
    __Vfunc_xtime8__53__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__53__x;
    __Vfunc_xtime8__53__x = 0;
    CData/*7:0*/ __Vfunc_xtime8__54__Vfuncout;
    __Vfunc_xtime8__54__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_xtime8__54__x;
    __Vfunc_xtime8__54__x = 0;
    VlQueue<CData/*7:0*/> __Vtask_decode_bitsliced_matrix__55__packed_data;
    __Vtask_decode_bitsliced_matrix__55__packed_data.atDefault() = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__byte_offset;
    __Vtask_decode_bitsliced_matrix__55__byte_offset = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__vector_count;
    __Vtask_decode_bitsliced_matrix__55__vector_count = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__m;
    __Vtask_decode_bitsliced_matrix__55__m = 0;
    VlQueue<CData/*3:0*/> __Vtask_decode_bitsliced_matrix__55__decoded;
    __Vtask_decode_bitsliced_matrix__55__decoded.atDefault() = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__vector_i;
    __Vtask_decode_bitsliced_matrix__55__vector_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__element_i;
    __Vtask_decode_bitsliced_matrix__55__element_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__legs;
    __Vtask_decode_bitsliced_matrix__55__legs = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__leg_i;
    __Vtask_decode_bitsliced_matrix__55__leg_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__bit_i;
    __Vtask_decode_bitsliced_matrix__55__bit_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__55__packed_bit;
    __Vtask_decode_bitsliced_matrix__55__packed_bit = 0;
    IData/*31:0*/ __Vfunc_mayo_p1_bytes__56__Vfuncout;
    __Vfunc_mayo_p1_bytes__56__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_p1_bytes__56__p;
    __Vfunc_mayo_p1_bytes__56__p = 0;
    VlQueue<CData/*7:0*/> __Vtask_decode_bitsliced_matrix__57__packed_data;
    __Vtask_decode_bitsliced_matrix__57__packed_data.atDefault() = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__byte_offset;
    __Vtask_decode_bitsliced_matrix__57__byte_offset = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__vector_count;
    __Vtask_decode_bitsliced_matrix__57__vector_count = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__m;
    __Vtask_decode_bitsliced_matrix__57__m = 0;
    VlQueue<CData/*3:0*/> __Vtask_decode_bitsliced_matrix__57__decoded;
    __Vtask_decode_bitsliced_matrix__57__decoded.atDefault() = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__vector_i;
    __Vtask_decode_bitsliced_matrix__57__vector_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__element_i;
    __Vtask_decode_bitsliced_matrix__57__element_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__legs;
    __Vtask_decode_bitsliced_matrix__57__legs = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__leg_i;
    __Vtask_decode_bitsliced_matrix__57__leg_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__bit_i;
    __Vtask_decode_bitsliced_matrix__57__bit_i = 0;
    IData/*31:0*/ __Vtask_decode_bitsliced_matrix__57__packed_bit;
    __Vtask_decode_bitsliced_matrix__57__packed_bit = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__parameter_set;
    __Vtask_compute_p3_upper__58__parameter_set = 0;
    VlQueue<CData/*3:0*/> __Vtask_compute_p3_upper__58__p1;
    __Vtask_compute_p3_upper__58__p1.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_compute_p3_upper__58__p2;
    __Vtask_compute_p3_upper__58__p2.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_compute_p3_upper__58__oil;
    __Vtask_compute_p3_upper__58__oil.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_compute_p3_upper__58__p3_upper;
    __Vtask_compute_p3_upper__58__p3_upper.atDefault() = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58____VlefCall_5__tri_index;
    __Vtask_compute_p3_upper__58____VlefCall_5__tri_index = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58____VlefCall_4__tri_index;
    __Vtask_compute_p3_upper__58____VlefCall_4__tri_index = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58____VlefCall_3__tri_index;
    __Vtask_compute_p3_upper__58____VlefCall_3__tri_index = 0;
    CData/*3:0*/ __Vtask_compute_p3_upper__58____VlefCall_2__gf16_mul;
    __Vtask_compute_p3_upper__58____VlefCall_2__gf16_mul = 0;
    CData/*3:0*/ __Vtask_compute_p3_upper__58____VlefCall_1__gf16_mul;
    __Vtask_compute_p3_upper__58____VlefCall_1__gf16_mul = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58____VlefCall_0__tri_index;
    __Vtask_compute_p3_upper__58____VlefCall_0__tri_index = 0;
    VlQueue<CData/*3:0*/> __Vtask_compute_p3_upper__58__po;
    __Vtask_compute_p3_upper__58__po.atDefault() = 0;
    VlQueue<CData/*3:0*/> __Vtask_compute_p3_upper__58__full;
    __Vtask_compute_p3_upper__58__full.atDefault() = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__m;
    __Vtask_compute_p3_upper__58__m = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__v;
    __Vtask_compute_p3_upper__58__v = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__o;
    __Vtask_compute_p3_upper__58__o = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__r;
    __Vtask_compute_p3_upper__58__r = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__c;
    __Vtask_compute_p3_upper__58__c = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__j;
    __Vtask_compute_p3_upper__58__j = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__q;
    __Vtask_compute_p3_upper__58__q = 0;
    IData/*31:0*/ __Vtask_compute_p3_upper__58__base;
    __Vtask_compute_p3_upper__58__base = 0;
    IData/*31:0*/ __Vfunc_mayo_m__59__Vfuncout;
    __Vfunc_mayo_m__59__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_m__59__p;
    __Vfunc_mayo_m__59__p = 0;
    IData/*31:0*/ __Vfunc_mayo_v__60__Vfuncout;
    __Vfunc_mayo_v__60__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_v__60__p;
    __Vfunc_mayo_v__60__p = 0;
    IData/*31:0*/ __Vfunc_mayo_v__60____VlefCall_1__mayo_o;
    __Vfunc_mayo_v__60____VlefCall_1__mayo_o = 0;
    IData/*31:0*/ __Vfunc_mayo_v__60____VlefCall_0__mayo_n;
    __Vfunc_mayo_v__60____VlefCall_0__mayo_n = 0;
    IData/*31:0*/ __Vfunc_mayo_n__61__Vfuncout;
    __Vfunc_mayo_n__61__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_n__61__p;
    __Vfunc_mayo_n__61__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o__62__Vfuncout;
    __Vfunc_mayo_o__62__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__62__p;
    __Vfunc_mayo_o__62__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o__63__Vfuncout;
    __Vfunc_mayo_o__63__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__63__p;
    __Vfunc_mayo_o__63__p = 0;
    IData/*31:0*/ __Vfunc_tri_index__64__Vfuncout;
    __Vfunc_tri_index__64__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tri_index__64__size;
    __Vfunc_tri_index__64__size = 0;
    IData/*31:0*/ __Vfunc_tri_index__64__row;
    __Vfunc_tri_index__64__row = 0;
    IData/*31:0*/ __Vfunc_tri_index__64__col;
    __Vfunc_tri_index__64__col = 0;
    CData/*3:0*/ __Vfunc_gf16_mul__65__Vfuncout;
    __Vfunc_gf16_mul__65__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_gf16_mul__65__a;
    __Vfunc_gf16_mul__65__a = 0;
    CData/*3:0*/ __Vfunc_gf16_mul__65__b;
    __Vfunc_gf16_mul__65__b = 0;
    CData/*3:0*/ __Vfunc_gf16_mul__66__Vfuncout;
    __Vfunc_gf16_mul__66__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_gf16_mul__66__a;
    __Vfunc_gf16_mul__66__a = 0;
    CData/*3:0*/ __Vfunc_gf16_mul__66__b;
    __Vfunc_gf16_mul__66__b = 0;
    IData/*31:0*/ __Vfunc_tri_index__67__Vfuncout;
    __Vfunc_tri_index__67__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tri_index__67__size;
    __Vfunc_tri_index__67__size = 0;
    IData/*31:0*/ __Vfunc_tri_index__67__row;
    __Vfunc_tri_index__67__row = 0;
    IData/*31:0*/ __Vfunc_tri_index__67__col;
    __Vfunc_tri_index__67__col = 0;
    IData/*31:0*/ __Vfunc_tri_index__68__Vfuncout;
    __Vfunc_tri_index__68__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tri_index__68__size;
    __Vfunc_tri_index__68__size = 0;
    IData/*31:0*/ __Vfunc_tri_index__68__row;
    __Vfunc_tri_index__68__row = 0;
    IData/*31:0*/ __Vfunc_tri_index__68__col;
    __Vfunc_tri_index__68__col = 0;
    IData/*31:0*/ __Vfunc_tri_index__69__Vfuncout;
    __Vfunc_tri_index__69__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tri_index__69__size;
    __Vfunc_tri_index__69__size = 0;
    IData/*31:0*/ __Vfunc_tri_index__69__row;
    __Vfunc_tri_index__69__row = 0;
    IData/*31:0*/ __Vfunc_tri_index__69__col;
    __Vfunc_tri_index__69__col = 0;
    IData/*31:0*/ __Vfunc_mayo_o__70__Vfuncout;
    __Vfunc_mayo_o__70__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__70__p;
    __Vfunc_mayo_o__70__p = 0;
    IData/*31:0*/ __Vfunc_mayo_o__71__Vfuncout;
    __Vfunc_mayo_o__71__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_o__71__p;
    __Vfunc_mayo_o__71__p = 0;
    IData/*31:0*/ __Vfunc_mayo_m__72__Vfuncout;
    __Vfunc_mayo_m__72__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_m__72__p;
    __Vfunc_mayo_m__72__p = 0;
    VlQueue<CData/*3:0*/> __Vtask_encode_bitsliced_matrix__73__decoded;
    __Vtask_encode_bitsliced_matrix__73__decoded.atDefault() = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__vector_count;
    __Vtask_encode_bitsliced_matrix__73__vector_count = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__m;
    __Vtask_encode_bitsliced_matrix__73__m = 0;
    VlQueue<CData/*7:0*/> __Vtask_encode_bitsliced_matrix__73__packed_data;
    __Vtask_encode_bitsliced_matrix__73__packed_data.atDefault() = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__vector_i;
    __Vtask_encode_bitsliced_matrix__73__vector_i = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__element_i;
    __Vtask_encode_bitsliced_matrix__73__element_i = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__legs;
    __Vtask_encode_bitsliced_matrix__73__legs = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__leg_i;
    __Vtask_encode_bitsliced_matrix__73__leg_i = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__bit_i;
    __Vtask_encode_bitsliced_matrix__73__bit_i = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__packed_bit;
    __Vtask_encode_bitsliced_matrix__73__packed_bit = 0;
    IData/*31:0*/ __Vtask_encode_bitsliced_matrix__73__i;
    __Vtask_encode_bitsliced_matrix__73__i = 0;
    IData/*31:0*/ __Vfunc_mayo_pk_bytes__74__Vfuncout;
    __Vfunc_mayo_pk_bytes__74__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mayo_pk_bytes__74__p;
    __Vfunc_mayo_pk_bytes__74__p = 0;
    IData/*31:0*/ __Vilp1;
    IData/*31:0*/ __Vilp2;
    IData/*31:0*/ __Vilp3;
    IData/*31:0*/ __Vilp4;
    IData/*31:0*/ __Vilp5;
    IData/*31:0*/ __Vilp6;
    IData/*31:0*/ __Vilp7;
    IData/*31:0*/ __Vilp8;
    IData/*31:0*/ __Vilp9;
    // Body
    {
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_pk.clear();
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_pk.atDefault() = 0;
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_sk.clear();
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_sk.atDefault() = 0;
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__ok = 0U;
        __Vtask_mayo_keypair_from_seed__3__expanded.clear();
        __Vtask_mayo_keypair_from_seed__3__expanded.atDefault() = 0;
        __Vtask_mayo_keypair_from_seed__3__seed_pk.clear();
        __Vtask_mayo_keypair_from_seed__3__seed_pk.atDefault() = 0;
        __Vtask_mayo_keypair_from_seed__3__p3_packed.clear();
        __Vtask_mayo_keypair_from_seed__3__p3_packed.atDefault() = 0;
        __Vtask_mayo_keypair_from_seed__3__oil.clear();
        __Vtask_mayo_keypair_from_seed__3__oil.atDefault() = 0;
        __Vtask_mayo_keypair_from_seed__3__p1.clear();
        __Vtask_mayo_keypair_from_seed__3__p1.atDefault() = 0;
        __Vtask_mayo_keypair_from_seed__3__p2.clear();
        __Vtask_mayo_keypair_from_seed__3__p2.atDefault() = 0;
        __Vtask_mayo_keypair_from_seed__3__p3.clear();
        __Vtask_mayo_keypair_from_seed__3__p3.atDefault() = 0;
        __Vtask_mayo_keypair_from_seed__3__i = 0U;
        __Vtask_mayo_keypair_from_seed__3__pk_seed_bytes = 0U;
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__ok = 0U;
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_pk.renew(0U);
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_sk.renew(0U);
        __Vfunc_mayo_sk_bytes__4__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_sk_bytes__4__Vfuncout = 0U;
        __Vfunc_mayo_sk_bytes__4__Vfuncout = (((1U 
                                                == __Vfunc_mayo_sk_bytes__4__p) 
                                               || (2U 
                                                   == __Vfunc_mayo_sk_bytes__4__p))
                                               ? 0x00000018U
                                               : ((3U 
                                                   == __Vfunc_mayo_sk_bytes__4__p)
                                                   ? 0x00000020U
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_sk_bytes__4__p)
                                                    ? 0x00000028U
                                                    : 0U)));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_0__mayo_sk_bytes 
            = __Vfunc_mayo_sk_bytes__4__Vfuncout;
        __Vfunc_mayo_n__5__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_n__5__Vfuncout = 0U;
        __Vfunc_mayo_n__5__Vfuncout = ((1U == __Vfunc_mayo_n__5__p)
                                        ? 0x00000042U
                                        : ((2U == __Vfunc_mayo_n__5__p)
                                            ? 0x0000004eU
                                            : ((3U 
                                                == __Vfunc_mayo_n__5__p)
                                                ? 0x00000063U
                                                : (
                                                   (5U 
                                                    == __Vfunc_mayo_n__5__p)
                                                    ? 0x00000085U
                                                    : 0U))));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_1__mayo_n 
            = __Vfunc_mayo_n__5__Vfuncout;
        if (((vlSelfRef.__Vtask_mayo_keypair_from_seed__3__secret_seed.size() 
              != __Vtask_mayo_keypair_from_seed__3____VlefCall_0__mayo_sk_bytes) 
             | (0U == __Vtask_mayo_keypair_from_seed__3____VlefCall_1__mayo_n))) {
            goto __Vlabel0;
        }
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_sk.renew(vlSelfRef.__Vtask_mayo_keypair_from_seed__3__secret_seed.size());
        __Vtask_mayo_keypair_from_seed__3__i = 0U;
        while (VL_LTS_III(32, __Vtask_mayo_keypair_from_seed__3__i, vlSelfRef.__Vtask_mayo_keypair_from_seed__3__secret_seed.size())) {
            vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_sk.atWrite(__Vtask_mayo_keypair_from_seed__3__i) 
                = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__secret_seed.at(__Vtask_mayo_keypair_from_seed__3__i);
            __Vtask_mayo_keypair_from_seed__3__i = 
                ((IData)(1U) + __Vtask_mayo_keypair_from_seed__3__i);
        }
        __Vfunc_mayo_pk_seed_bytes__6__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_pk_seed_bytes__6__Vfuncout = 0U;
        __Vfunc_mayo_n__7__p = __Vfunc_mayo_pk_seed_bytes__6__p;
        __Vfunc_mayo_n__7__Vfuncout = 0U;
        __Vfunc_mayo_n__7__Vfuncout = ((1U == __Vfunc_mayo_n__7__p)
                                        ? 0x00000042U
                                        : ((2U == __Vfunc_mayo_n__7__p)
                                            ? 0x0000004eU
                                            : ((3U 
                                                == __Vfunc_mayo_n__7__p)
                                                ? 0x00000063U
                                                : (
                                                   (5U 
                                                    == __Vfunc_mayo_n__7__p)
                                                    ? 0x00000085U
                                                    : 0U))));
        __Vfunc_mayo_pk_seed_bytes__6____VlefCall_0__mayo_n 
            = __Vfunc_mayo_n__7__Vfuncout;
        __Vfunc_mayo_pk_seed_bytes__6__Vfuncout = (
                                                   (0U 
                                                    == __Vfunc_mayo_pk_seed_bytes__6____VlefCall_0__mayo_n)
                                                    ? 0U
                                                    : 0x00000010U);
        __Vtask_mayo_keypair_from_seed__3__pk_seed_bytes 
            = __Vfunc_mayo_pk_seed_bytes__6__Vfuncout;
        __Vfunc_mayo_o_bytes__8__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_o_bytes__8__Vfuncout = 0U;
        __Vfunc_mayo_o_bytes__8__Vfuncout = ((1U == __Vfunc_mayo_o_bytes__8__p)
                                              ? 0x000000e8U
                                              : ((2U 
                                                  == __Vfunc_mayo_o_bytes__8__p)
                                                  ? 0x0000021cU
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o_bytes__8__p)
                                                   ? 0x000001bdU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o_bytes__8__p)
                                                    ? 0x000002d6U
                                                    : 0U))));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_2__mayo_o_bytes 
            = __Vfunc_mayo_o_bytes__8__Vfuncout;
        __Vtask_shake256__9__out_len = (__Vtask_mayo_keypair_from_seed__3__pk_seed_bytes 
                                        + __Vtask_mayo_keypair_from_seed__3____VlefCall_2__mayo_o_bytes);
        __Vtask_shake256__9__message = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__secret_seed;
        __Vtask_shake256__9__digest.clear();
        __Vtask_shake256__9__digest.atDefault() = 0;
        VL_ZERO_W(1600, __Vtask_shake256__9__state);
        __Vtask_shake256__9__i = 0U;
        __Vtask_shake256__9__pos = 0U;
        __Vtask_shake256__9__take = 0U;
        __Vtask_shake256__9__out_pos = 0U;
        __Vtask_shake256__9__digest.renew(__Vtask_shake256__9__out_len);
        VL_ASSIGN_W(1600, __Vtask_shake256__9__state, Vtb_round1_native_param__ConstPool__CONST_ha4affa7d_0);
        __Vtask_shake256__9__pos = 0U;
        while (VL_LTES_III(32, 0x00000088U, (__Vtask_shake256__9__message.size() 
                                             - __Vtask_shake256__9__pos))) {
            __Vtask_shake256__9__i = 0U;
            while (VL_GTS_III(32, 0x00000088U, __Vtask_shake256__9__i)) {
                if (VL_LIKELY(((0x063fU >= (0x000007ffU 
                                            & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))))) {
                    VL_ASSIGNSEL_WI(1600, 8, (0x000007ffU 
                                              & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)), __Vtask_shake256__9__state, 
                                    (0x000000ffU & 
                                     (((0x063fU >= 
                                        (0x000007ffU 
                                         & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                                        ? (((0U == 
                                             (0x0000001fU 
                                              & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                                             ? 0U : 
                                            (__Vtask_shake256__9__state
                                             [(((IData)(7U) 
                                                + (0x000007ffU 
                                                   & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))) 
                                               >> 5U)] 
                                             << ((IData)(0x00000020U) 
                                                 - 
                                                 (0x0000001fU 
                                                  & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))))) 
                                           | (__Vtask_shake256__9__state
                                              [(0x0000003fU 
                                                & (VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i) 
                                                   >> 5U))] 
                                              >> (0x0000001fU 
                                                  & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))))
                                        : 0U) ^ __Vtask_shake256__9__message.at(
                                                                                (__Vtask_shake256__9__pos 
                                                                                + __Vtask_shake256__9__i)))));
                }
                __Vtask_shake256__9__i = ((IData)(1U) 
                                          + __Vtask_shake256__9__i);
            }
            __Vilp1 = 0U;
            while ((__Vilp1 <= 0x00000031U)) {
                __Vfunc_keccak_f1600_ref__10__state_in[__Vilp1] 
                    = __Vtask_shake256__9__state[__Vilp1];
                __Vilp1 = ((IData)(1U) + __Vilp1);
            }
            VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__10__Vfuncout);
            for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
                __Vfunc_keccak_f1600_ref__10__a[__Vi0] = 0;
            }
            for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
                __Vfunc_keccak_f1600_ref__10__b[__Vi0] = 0;
            }
            for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
                __Vfunc_keccak_f1600_ref__10__c[__Vi0] = 0;
            }
            for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
                __Vfunc_keccak_f1600_ref__10__d[__Vi0] = 0;
            }
            VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__10__result);
            __Vfunc_keccak_f1600_ref__10__rnd = 0U;
            __Vfunc_keccak_f1600_ref__10__a[0U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[1U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[0U])));
            __Vfunc_keccak_f1600_ref__10__a[1U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[3U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[2U])));
            __Vfunc_keccak_f1600_ref__10__a[2U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[5U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[4U])));
            __Vfunc_keccak_f1600_ref__10__a[3U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[7U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[6U])));
            __Vfunc_keccak_f1600_ref__10__a[4U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[9U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[8U])));
            __Vfunc_keccak_f1600_ref__10__a[5U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[11U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[10U])));
            __Vfunc_keccak_f1600_ref__10__a[6U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[13U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[12U])));
            __Vfunc_keccak_f1600_ref__10__a[7U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[15U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[14U])));
            __Vfunc_keccak_f1600_ref__10__a[8U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[17U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[16U])));
            __Vfunc_keccak_f1600_ref__10__a[9U] = (
                                                   ((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[19U])) 
                                                    << 0x00000020U) 
                                                   | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[18U])));
            __Vfunc_keccak_f1600_ref__10__a[10U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[21U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[20U])));
            __Vfunc_keccak_f1600_ref__10__a[11U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[23U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[22U])));
            __Vfunc_keccak_f1600_ref__10__a[12U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[25U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[24U])));
            __Vfunc_keccak_f1600_ref__10__a[13U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[27U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[26U])));
            __Vfunc_keccak_f1600_ref__10__a[14U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[29U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[28U])));
            __Vfunc_keccak_f1600_ref__10__a[15U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[31U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[30U])));
            __Vfunc_keccak_f1600_ref__10__a[16U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[33U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[32U])));
            __Vfunc_keccak_f1600_ref__10__a[17U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[35U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[34U])));
            __Vfunc_keccak_f1600_ref__10__a[18U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[37U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[36U])));
            __Vfunc_keccak_f1600_ref__10__a[19U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[39U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[38U])));
            __Vfunc_keccak_f1600_ref__10__a[20U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[41U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[40U])));
            __Vfunc_keccak_f1600_ref__10__a[21U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[43U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[42U])));
            __Vfunc_keccak_f1600_ref__10__a[22U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[45U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[44U])));
            __Vfunc_keccak_f1600_ref__10__a[23U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[47U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[46U])));
            __Vfunc_keccak_f1600_ref__10__a[24U] = 
                (((QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[49U])) 
                  << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__10__state_in[48U])));
            __Vfunc_keccak_f1600_ref__10__rnd = 0U;
            while (VL_GTS_III(32, 0x00000018U, __Vfunc_keccak_f1600_ref__10__rnd)) {
                __Vfunc_keccak_f1600_ref__10__c[0U] 
                    = ((((__Vfunc_keccak_f1600_ref__10__a[0U] 
                          ^ __Vfunc_keccak_f1600_ref__10__a[5U]) 
                         ^ __Vfunc_keccak_f1600_ref__10__a[10U]) 
                        ^ __Vfunc_keccak_f1600_ref__10__a[15U]) 
                       ^ __Vfunc_keccak_f1600_ref__10__a[20U]);
                __Vfunc_keccak_f1600_ref__10__c[1U] 
                    = ((((__Vfunc_keccak_f1600_ref__10__a[1U] 
                          ^ __Vfunc_keccak_f1600_ref__10__a[6U]) 
                         ^ __Vfunc_keccak_f1600_ref__10__a[11U]) 
                        ^ __Vfunc_keccak_f1600_ref__10__a[16U]) 
                       ^ __Vfunc_keccak_f1600_ref__10__a[21U]);
                __Vfunc_keccak_f1600_ref__10__c[2U] 
                    = ((((__Vfunc_keccak_f1600_ref__10__a[2U] 
                          ^ __Vfunc_keccak_f1600_ref__10__a[7U]) 
                         ^ __Vfunc_keccak_f1600_ref__10__a[12U]) 
                        ^ __Vfunc_keccak_f1600_ref__10__a[17U]) 
                       ^ __Vfunc_keccak_f1600_ref__10__a[22U]);
                __Vfunc_keccak_f1600_ref__10__c[3U] 
                    = ((((__Vfunc_keccak_f1600_ref__10__a[3U] 
                          ^ __Vfunc_keccak_f1600_ref__10__a[8U]) 
                         ^ __Vfunc_keccak_f1600_ref__10__a[13U]) 
                        ^ __Vfunc_keccak_f1600_ref__10__a[18U]) 
                       ^ __Vfunc_keccak_f1600_ref__10__a[23U]);
                __Vfunc_keccak_f1600_ref__10__c[4U] 
                    = ((((__Vfunc_keccak_f1600_ref__10__a[4U] 
                          ^ __Vfunc_keccak_f1600_ref__10__a[9U]) 
                         ^ __Vfunc_keccak_f1600_ref__10__a[14U]) 
                        ^ __Vfunc_keccak_f1600_ref__10__a[19U]) 
                       ^ __Vfunc_keccak_f1600_ref__10__a[24U]);
                __Vfunc_rotl64__11__x = __Vfunc_keccak_f1600_ref__10__c[1U];
                __Vfunc_rotl64__11__Vfuncout = 0;
                __Vfunc_rotl64__11__Vfuncout = ((__Vfunc_rotl64__11__x 
                                                 << 1U) 
                                                | (__Vfunc_rotl64__11__x 
                                                   >> 0x0000003fU));
                __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64 
                    = __Vfunc_rotl64__11__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__d[0U] 
                    = (__Vfunc_keccak_f1600_ref__10__c[4U] 
                       ^ __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64);
                __Vfunc_rotl64__11__x = __Vfunc_keccak_f1600_ref__10__c[2U];
                __Vfunc_rotl64__11__Vfuncout = 0;
                __Vfunc_rotl64__11__Vfuncout = ((__Vfunc_rotl64__11__x 
                                                 << 1U) 
                                                | (__Vfunc_rotl64__11__x 
                                                   >> 0x0000003fU));
                __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64 
                    = __Vfunc_rotl64__11__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__d[1U] 
                    = (__Vfunc_keccak_f1600_ref__10__c[0U] 
                       ^ __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64);
                __Vfunc_rotl64__11__x = __Vfunc_keccak_f1600_ref__10__c[3U];
                __Vfunc_rotl64__11__Vfuncout = 0;
                __Vfunc_rotl64__11__Vfuncout = ((__Vfunc_rotl64__11__x 
                                                 << 1U) 
                                                | (__Vfunc_rotl64__11__x 
                                                   >> 0x0000003fU));
                __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64 
                    = __Vfunc_rotl64__11__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__d[2U] 
                    = (__Vfunc_keccak_f1600_ref__10__c[1U] 
                       ^ __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64);
                __Vfunc_rotl64__11__x = __Vfunc_keccak_f1600_ref__10__c[4U];
                __Vfunc_rotl64__11__Vfuncout = 0;
                __Vfunc_rotl64__11__Vfuncout = ((__Vfunc_rotl64__11__x 
                                                 << 1U) 
                                                | (__Vfunc_rotl64__11__x 
                                                   >> 0x0000003fU));
                __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64 
                    = __Vfunc_rotl64__11__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__d[3U] 
                    = (__Vfunc_keccak_f1600_ref__10__c[2U] 
                       ^ __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64);
                __Vfunc_rotl64__11__x = __Vfunc_keccak_f1600_ref__10__c[0U];
                __Vfunc_rotl64__11__Vfuncout = 0;
                __Vfunc_rotl64__11__Vfuncout = ((__Vfunc_rotl64__11__x 
                                                 << 1U) 
                                                | (__Vfunc_rotl64__11__x 
                                                   >> 0x0000003fU));
                __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64 
                    = __Vfunc_rotl64__11__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__d[4U] 
                    = (__Vfunc_keccak_f1600_ref__10__c[3U] 
                       ^ __Vfunc_keccak_f1600_ref__10____VlefCall_0__rotl64);
                __Vfunc_keccak_f1600_ref__10__a[0U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[0U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[0U]);
                __Vfunc_keccak_f1600_ref__10__a[1U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[1U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[1U]);
                __Vfunc_keccak_f1600_ref__10__a[2U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[2U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[2U]);
                __Vfunc_keccak_f1600_ref__10__a[3U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[3U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[3U]);
                __Vfunc_keccak_f1600_ref__10__a[4U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[4U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[4U]);
                __Vfunc_keccak_f1600_ref__10__a[5U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[5U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[0U]);
                __Vfunc_keccak_f1600_ref__10__a[6U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[6U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[1U]);
                __Vfunc_keccak_f1600_ref__10__a[7U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[7U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[2U]);
                __Vfunc_keccak_f1600_ref__10__a[8U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[8U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[3U]);
                __Vfunc_keccak_f1600_ref__10__a[9U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[9U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[4U]);
                __Vfunc_keccak_f1600_ref__10__a[10U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[10U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[0U]);
                __Vfunc_keccak_f1600_ref__10__a[11U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[11U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[1U]);
                __Vfunc_keccak_f1600_ref__10__a[12U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[12U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[2U]);
                __Vfunc_keccak_f1600_ref__10__a[13U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[13U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[3U]);
                __Vfunc_keccak_f1600_ref__10__a[14U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[14U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[4U]);
                __Vfunc_keccak_f1600_ref__10__a[15U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[15U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[0U]);
                __Vfunc_keccak_f1600_ref__10__a[16U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[16U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[1U]);
                __Vfunc_keccak_f1600_ref__10__a[17U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[17U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[2U]);
                __Vfunc_keccak_f1600_ref__10__a[18U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[18U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[3U]);
                __Vfunc_keccak_f1600_ref__10__a[19U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[19U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[4U]);
                __Vfunc_keccak_f1600_ref__10__a[20U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[20U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[0U]);
                __Vfunc_keccak_f1600_ref__10__a[21U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[21U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[1U]);
                __Vfunc_keccak_f1600_ref__10__a[22U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[22U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[2U]);
                __Vfunc_keccak_f1600_ref__10__a[23U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[23U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[3U]);
                __Vfunc_keccak_f1600_ref__10__a[24U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[24U] 
                       ^ __Vfunc_keccak_f1600_ref__10__d[4U]);
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[0U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel1;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel1: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[0U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 1U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[1U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel2;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel2: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[10U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000003eU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[2U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel3;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel3: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[20U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000001cU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[3U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel4;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel4: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[5U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000001bU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[4U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel5;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel5: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[15U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000024U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[5U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel6;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel6: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[16U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000002cU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[6U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel7;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel7: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[1U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 6U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[7U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel8;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel8: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[11U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000037U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[8U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel9;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel9: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[21U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000014U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[9U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel10;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel10: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[6U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 3U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[10U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel11;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel11: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[7U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000000aU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[11U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel12;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel12: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[17U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000002bU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[12U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel13;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel13: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[2U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000019U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[13U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel14;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel14: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[12U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000027U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[14U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel15;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel15: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[22U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000029U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[15U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel16;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel16: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[23U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000002dU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[16U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel17;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel17: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[8U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000000fU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[17U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel18;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel18: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[18U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000015U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[18U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel19;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel19: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[3U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 8U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[19U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel20;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel20: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[13U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000012U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[20U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel21;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel21: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[14U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 2U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[21U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel22;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel22: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[24U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000003dU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[22U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel23;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel23: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[9U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x00000038U;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[23U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel24;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel24: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[19U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_rho__12__Vfuncout = 0U;
                __Vfunc_keccak_rho__12__Vfuncout = 0x0000000eU;
                __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho 
                    = __Vfunc_keccak_rho__12__Vfuncout;
                __Vfunc_rotl64__13__n = __Vfunc_keccak_f1600_ref__10____VlefCall_1__keccak_rho;
                __Vfunc_rotl64__13__x = __Vfunc_keccak_f1600_ref__10__a[24U];
                {
                    __Vfunc_rotl64__13__Vfuncout = 0;
                    if ((0U == __Vfunc_rotl64__13__n)) {
                        __Vfunc_rotl64__13__Vfuncout 
                            = __Vfunc_rotl64__13__x;
                        goto __Vlabel25;
                    }
                    __Vfunc_rotl64__13__Vfuncout = 
                        (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__13__x, __Vfunc_rotl64__13__n) 
                         | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__13__x, 
                                         ((IData)(0x00000040U) 
                                          - __Vfunc_rotl64__13__n)));
                    __Vlabel25: ;
                }
                __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64 
                    = __Vfunc_rotl64__13__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__b[4U] 
                    = __Vfunc_keccak_f1600_ref__10____VlefCall_2__rotl64;
                __Vfunc_keccak_f1600_ref__10__a[0U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[0U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[1U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[2U]));
                __Vfunc_keccak_f1600_ref__10__a[1U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[1U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[2U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[3U]));
                __Vfunc_keccak_f1600_ref__10__a[2U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[2U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[3U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[4U]));
                __Vfunc_keccak_f1600_ref__10__a[3U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[3U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[4U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[0U]));
                __Vfunc_keccak_f1600_ref__10__a[4U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[4U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[0U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[1U]));
                __Vfunc_keccak_f1600_ref__10__a[5U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[5U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[6U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[7U]));
                __Vfunc_keccak_f1600_ref__10__a[6U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[6U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[7U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[8U]));
                __Vfunc_keccak_f1600_ref__10__a[7U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[7U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[8U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[9U]));
                __Vfunc_keccak_f1600_ref__10__a[8U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[8U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[9U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[5U]));
                __Vfunc_keccak_f1600_ref__10__a[9U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[9U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[5U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[6U]));
                __Vfunc_keccak_f1600_ref__10__a[10U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[10U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[11U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[12U]));
                __Vfunc_keccak_f1600_ref__10__a[11U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[11U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[12U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[13U]));
                __Vfunc_keccak_f1600_ref__10__a[12U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[12U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[13U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[14U]));
                __Vfunc_keccak_f1600_ref__10__a[13U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[13U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[14U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[10U]));
                __Vfunc_keccak_f1600_ref__10__a[14U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[14U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[10U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[11U]));
                __Vfunc_keccak_f1600_ref__10__a[15U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[15U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[16U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[17U]));
                __Vfunc_keccak_f1600_ref__10__a[16U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[16U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[17U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[18U]));
                __Vfunc_keccak_f1600_ref__10__a[17U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[17U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[18U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[19U]));
                __Vfunc_keccak_f1600_ref__10__a[18U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[18U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[19U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[15U]));
                __Vfunc_keccak_f1600_ref__10__a[19U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[19U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[15U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[16U]));
                __Vfunc_keccak_f1600_ref__10__a[20U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[20U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[21U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[22U]));
                __Vfunc_keccak_f1600_ref__10__a[21U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[21U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[22U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[23U]));
                __Vfunc_keccak_f1600_ref__10__a[22U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[22U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[23U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[24U]));
                __Vfunc_keccak_f1600_ref__10__a[23U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[23U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[24U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[20U]));
                __Vfunc_keccak_f1600_ref__10__a[24U] 
                    = (__Vfunc_keccak_f1600_ref__10__b[24U] 
                       ^ ((~ __Vfunc_keccak_f1600_ref__10__b[20U]) 
                          & __Vfunc_keccak_f1600_ref__10__b[21U]));
                __Vfunc_keccak_rc__14__r = __Vfunc_keccak_f1600_ref__10__rnd;
                __Vfunc_keccak_rc__14__Vfuncout = 0;
                __Vfunc_keccak_rc__14__Vfuncout = (
                                                   ((((((((0U 
                                                           == __Vfunc_keccak_rc__14__r) 
                                                          | (1U 
                                                             == __Vfunc_keccak_rc__14__r)) 
                                                         | (2U 
                                                            == __Vfunc_keccak_rc__14__r)) 
                                                        | (3U 
                                                           == __Vfunc_keccak_rc__14__r)) 
                                                       | (4U 
                                                          == __Vfunc_keccak_rc__14__r)) 
                                                      | (5U 
                                                         == __Vfunc_keccak_rc__14__r)) 
                                                     | (6U 
                                                        == __Vfunc_keccak_rc__14__r)) 
                                                    | (7U 
                                                       == __Vfunc_keccak_rc__14__r))
                                                    ? 
                                                   ((0U 
                                                     == __Vfunc_keccak_rc__14__r)
                                                     ? 1ULL
                                                     : 
                                                    ((1U 
                                                      == __Vfunc_keccak_rc__14__r)
                                                      ? 0x0000000000008082ULL
                                                      : 
                                                     ((2U 
                                                       == __Vfunc_keccak_rc__14__r)
                                                       ? 0x800000000000808aULL
                                                       : 
                                                      ((3U 
                                                        == __Vfunc_keccak_rc__14__r)
                                                        ? 0x8000000080008000ULL
                                                        : 
                                                       ((4U 
                                                         == __Vfunc_keccak_rc__14__r)
                                                         ? 0x000000000000808bULL
                                                         : 
                                                        ((5U 
                                                          == __Vfunc_keccak_rc__14__r)
                                                          ? 0x0000000080000001ULL
                                                          : 
                                                         ((6U 
                                                           == __Vfunc_keccak_rc__14__r)
                                                           ? 0x8000000080008081ULL
                                                           : 0x8000000000008009ULL)))))))
                                                    : 
                                                   (((((((((8U 
                                                            == __Vfunc_keccak_rc__14__r) 
                                                           | (9U 
                                                              == __Vfunc_keccak_rc__14__r)) 
                                                          | (0x0000000aU 
                                                             == __Vfunc_keccak_rc__14__r)) 
                                                         | (0x0000000bU 
                                                            == __Vfunc_keccak_rc__14__r)) 
                                                        | (0x0000000cU 
                                                           == __Vfunc_keccak_rc__14__r)) 
                                                       | (0x0000000dU 
                                                          == __Vfunc_keccak_rc__14__r)) 
                                                      | (0x0000000eU 
                                                         == __Vfunc_keccak_rc__14__r)) 
                                                     | (0x0000000fU 
                                                        == __Vfunc_keccak_rc__14__r))
                                                     ? 
                                                    ((8U 
                                                      == __Vfunc_keccak_rc__14__r)
                                                      ? 0x000000000000008aULL
                                                      : 
                                                     ((9U 
                                                       == __Vfunc_keccak_rc__14__r)
                                                       ? 0x0000000000000088ULL
                                                       : 
                                                      ((0x0000000aU 
                                                        == __Vfunc_keccak_rc__14__r)
                                                        ? 0x0000000080008009ULL
                                                        : 
                                                       ((0x0000000bU 
                                                         == __Vfunc_keccak_rc__14__r)
                                                         ? 0x000000008000000aULL
                                                         : 
                                                        ((0x0000000cU 
                                                          == __Vfunc_keccak_rc__14__r)
                                                          ? 0x000000008000808bULL
                                                          : 
                                                         ((0x0000000dU 
                                                           == __Vfunc_keccak_rc__14__r)
                                                           ? 0x800000000000008bULL
                                                           : 
                                                          ((0x0000000eU 
                                                            == __Vfunc_keccak_rc__14__r)
                                                            ? 0x8000000000008089ULL
                                                            : 0x8000000000008003ULL)))))))
                                                     : 
                                                    ((0x00000010U 
                                                      == __Vfunc_keccak_rc__14__r)
                                                      ? 0x8000000000008002ULL
                                                      : 
                                                     ((0x00000011U 
                                                       == __Vfunc_keccak_rc__14__r)
                                                       ? 0x8000000000000080ULL
                                                       : 
                                                      ((0x00000012U 
                                                        == __Vfunc_keccak_rc__14__r)
                                                        ? 0x000000000000800aULL
                                                        : 
                                                       ((0x00000013U 
                                                         == __Vfunc_keccak_rc__14__r)
                                                         ? 0x800000008000000aULL
                                                         : 
                                                        ((0x00000014U 
                                                          == __Vfunc_keccak_rc__14__r)
                                                          ? 0x8000000080008081ULL
                                                          : 
                                                         ((0x00000015U 
                                                           == __Vfunc_keccak_rc__14__r)
                                                           ? 0x8000000000008080ULL
                                                           : 
                                                          ((0x00000016U 
                                                            == __Vfunc_keccak_rc__14__r)
                                                            ? 0x0000000080000001ULL
                                                            : 0x8000000080008008ULL)))))))));
                __Vfunc_keccak_f1600_ref__10____VlefCall_3__keccak_rc 
                    = __Vfunc_keccak_rc__14__Vfuncout;
                __Vfunc_keccak_f1600_ref__10__a[0U] 
                    = (__Vfunc_keccak_f1600_ref__10__a[0U] 
                       ^ __Vfunc_keccak_f1600_ref__10____VlefCall_3__keccak_rc);
                __Vfunc_keccak_f1600_ref__10__rnd = 
                    ((IData)(1U) + __Vfunc_keccak_f1600_ref__10__rnd);
            }
            VL_ASSIGN_W(1600, __Vfunc_keccak_f1600_ref__10__result, Vtb_round1_native_param__ConstPool__CONST_ha4affa7d_0);
            __Vfunc_keccak_f1600_ref__10__result[0U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[0U]);
            __Vfunc_keccak_f1600_ref__10__result[1U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[0U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[2U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[1U]);
            __Vfunc_keccak_f1600_ref__10__result[3U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[1U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[4U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[2U]);
            __Vfunc_keccak_f1600_ref__10__result[5U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[2U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[6U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[3U]);
            __Vfunc_keccak_f1600_ref__10__result[7U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[3U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[8U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[4U]);
            __Vfunc_keccak_f1600_ref__10__result[9U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[4U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[10U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[5U]);
            __Vfunc_keccak_f1600_ref__10__result[11U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[5U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[12U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[6U]);
            __Vfunc_keccak_f1600_ref__10__result[13U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[6U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[14U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[7U]);
            __Vfunc_keccak_f1600_ref__10__result[15U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[7U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[16U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[8U]);
            __Vfunc_keccak_f1600_ref__10__result[17U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[8U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[18U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[9U]);
            __Vfunc_keccak_f1600_ref__10__result[19U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[9U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[20U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[10U]);
            __Vfunc_keccak_f1600_ref__10__result[21U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[10U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[22U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[11U]);
            __Vfunc_keccak_f1600_ref__10__result[23U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[11U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[24U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[12U]);
            __Vfunc_keccak_f1600_ref__10__result[25U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[12U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[26U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[13U]);
            __Vfunc_keccak_f1600_ref__10__result[27U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[13U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[28U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[14U]);
            __Vfunc_keccak_f1600_ref__10__result[29U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[14U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[30U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[15U]);
            __Vfunc_keccak_f1600_ref__10__result[31U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[15U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[32U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[16U]);
            __Vfunc_keccak_f1600_ref__10__result[33U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[16U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[34U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[17U]);
            __Vfunc_keccak_f1600_ref__10__result[35U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[17U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[36U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[18U]);
            __Vfunc_keccak_f1600_ref__10__result[37U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[18U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[38U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[19U]);
            __Vfunc_keccak_f1600_ref__10__result[39U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[19U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[40U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[20U]);
            __Vfunc_keccak_f1600_ref__10__result[41U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[20U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[42U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[21U]);
            __Vfunc_keccak_f1600_ref__10__result[43U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[21U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[44U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[22U]);
            __Vfunc_keccak_f1600_ref__10__result[45U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[22U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[46U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[23U]);
            __Vfunc_keccak_f1600_ref__10__result[47U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[23U] 
                           >> 0x00000020U));
            __Vfunc_keccak_f1600_ref__10__result[48U] 
                = (IData)(__Vfunc_keccak_f1600_ref__10__a[24U]);
            __Vfunc_keccak_f1600_ref__10__result[49U] 
                = (IData)((__Vfunc_keccak_f1600_ref__10__a[24U] 
                           >> 0x00000020U));
            __Vilp2 = 0U;
            while ((__Vilp2 <= 0x00000031U)) {
                __Vfunc_keccak_f1600_ref__10__Vfuncout[__Vilp2] 
                    = __Vfunc_keccak_f1600_ref__10__result
                    [__Vilp2];
                __Vilp2 = ((IData)(1U) + __Vilp2);
            }
            __Vilp3 = 0U;
            while ((__Vilp3 <= 0x00000031U)) {
                __Vtask_shake256__9__state[__Vilp3] 
                    = __Vfunc_keccak_f1600_ref__10__Vfuncout
                    [__Vilp3];
                __Vilp3 = ((IData)(1U) + __Vilp3);
            }
            __Vtask_shake256__9__pos = ((IData)(0x00000088U) 
                                        + __Vtask_shake256__9__pos);
        }
        __Vtask_shake256__9__i = 0U;
        while (VL_LTS_III(32, __Vtask_shake256__9__i, 
                          (__Vtask_shake256__9__message.size() 
                           - __Vtask_shake256__9__pos))) {
            if (VL_LIKELY(((0x063fU >= (0x000007ffU 
                                        & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))))) {
                VL_ASSIGNSEL_WI(1600, 8, (0x000007ffU 
                                          & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)), __Vtask_shake256__9__state, 
                                (0x000000ffU & (((0x063fU 
                                                  >= 
                                                  (0x000007ffU 
                                                   & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                                                  ? 
                                                 (((0U 
                                                    == 
                                                    (0x0000001fU 
                                                     & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                                                    ? 0U
                                                    : 
                                                   (__Vtask_shake256__9__state
                                                    [
                                                    (((IData)(7U) 
                                                      + 
                                                      (0x000007ffU 
                                                       & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))) 
                                                     >> 5U)] 
                                                    << 
                                                    ((IData)(0x00000020U) 
                                                     - 
                                                     (0x0000001fU 
                                                      & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))))) 
                                                  | (__Vtask_shake256__9__state
                                                     [
                                                     (0x0000003fU 
                                                      & (VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i) 
                                                         >> 5U))] 
                                                     >> 
                                                     (0x0000001fU 
                                                      & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))))
                                                  : 0U) 
                                                ^ __Vtask_shake256__9__message.at(
                                                                                (__Vtask_shake256__9__pos 
                                                                                + __Vtask_shake256__9__i)))));
            }
            __Vtask_shake256__9__i = ((IData)(1U) + __Vtask_shake256__9__i);
        }
        __Vtask_shake256__9__i = (__Vtask_shake256__9__message.size() 
                                  - __Vtask_shake256__9__pos);
        if (VL_LIKELY(((0x063fU >= (0x000007ffU & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))))) {
            VL_ASSIGNSEL_WI(1600, 8, (0x000007ffU & 
                                      VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)), __Vtask_shake256__9__state, 
                            (0x000000ffU & (0x1fU ^ 
                                            ((0x063fU 
                                              >= (0x000007ffU 
                                                  & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                                              ? (((0U 
                                                   == 
                                                   (0x0000001fU 
                                                    & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                                                   ? 0U
                                                   : 
                                                  (__Vtask_shake256__9__state
                                                   [
                                                   (((IData)(7U) 
                                                     + 
                                                     (0x000007ffU 
                                                      & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))) 
                                                    >> 5U)] 
                                                   << 
                                                   ((IData)(0x00000020U) 
                                                    - 
                                                    (0x0000001fU 
                                                     & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))))) 
                                                 | (__Vtask_shake256__9__state
                                                    [
                                                    (0x0000003fU 
                                                     & (VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i) 
                                                        >> 5U))] 
                                                    >> 
                                                    (0x0000001fU 
                                                     & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))))
                                              : 0U))));
        }
        __Vtask_shake256__9__state[33U] = ((0x00ffffffU 
                                            & __Vtask_shake256__9__state[33U]) 
                                           | (0xff000000U 
                                              & (0x80000000U 
                                                 ^ 
                                                 (0xff000000U 
                                                  & __Vtask_shake256__9__state[33U]))));
        __Vilp4 = 0U;
        while ((__Vilp4 <= 0x00000031U)) {
            __Vfunc_keccak_f1600_ref__15__state_in[__Vilp4] 
                = __Vtask_shake256__9__state[__Vilp4];
            __Vilp4 = ((IData)(1U) + __Vilp4);
        }
        VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__15__Vfuncout);
        for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
            __Vfunc_keccak_f1600_ref__15__a[__Vi0] = 0;
        }
        for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
            __Vfunc_keccak_f1600_ref__15__b[__Vi0] = 0;
        }
        for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
            __Vfunc_keccak_f1600_ref__15__c[__Vi0] = 0;
        }
        for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
            __Vfunc_keccak_f1600_ref__15__d[__Vi0] = 0;
        }
        VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__15__result);
        __Vfunc_keccak_f1600_ref__15__rnd = 0U;
        __Vfunc_keccak_f1600_ref__15__a[0U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[1U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[0U])));
        __Vfunc_keccak_f1600_ref__15__a[1U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[3U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[2U])));
        __Vfunc_keccak_f1600_ref__15__a[2U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[5U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[4U])));
        __Vfunc_keccak_f1600_ref__15__a[3U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[7U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[6U])));
        __Vfunc_keccak_f1600_ref__15__a[4U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[9U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[8U])));
        __Vfunc_keccak_f1600_ref__15__a[5U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[11U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[10U])));
        __Vfunc_keccak_f1600_ref__15__a[6U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[13U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[12U])));
        __Vfunc_keccak_f1600_ref__15__a[7U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[15U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[14U])));
        __Vfunc_keccak_f1600_ref__15__a[8U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[17U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[16U])));
        __Vfunc_keccak_f1600_ref__15__a[9U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[19U])) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[18U])));
        __Vfunc_keccak_f1600_ref__15__a[10U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[21U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[20U])));
        __Vfunc_keccak_f1600_ref__15__a[11U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[23U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[22U])));
        __Vfunc_keccak_f1600_ref__15__a[12U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[25U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[24U])));
        __Vfunc_keccak_f1600_ref__15__a[13U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[27U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[26U])));
        __Vfunc_keccak_f1600_ref__15__a[14U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[29U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[28U])));
        __Vfunc_keccak_f1600_ref__15__a[15U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[31U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[30U])));
        __Vfunc_keccak_f1600_ref__15__a[16U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[33U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[32U])));
        __Vfunc_keccak_f1600_ref__15__a[17U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[35U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[34U])));
        __Vfunc_keccak_f1600_ref__15__a[18U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[37U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[36U])));
        __Vfunc_keccak_f1600_ref__15__a[19U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[39U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[38U])));
        __Vfunc_keccak_f1600_ref__15__a[20U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[41U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[40U])));
        __Vfunc_keccak_f1600_ref__15__a[21U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[43U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[42U])));
        __Vfunc_keccak_f1600_ref__15__a[22U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[45U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[44U])));
        __Vfunc_keccak_f1600_ref__15__a[23U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[47U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[46U])));
        __Vfunc_keccak_f1600_ref__15__a[24U] = (((QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[49U])) 
                                                 << 0x00000020U) 
                                                | (QData)((IData)(__Vfunc_keccak_f1600_ref__15__state_in[48U])));
        __Vfunc_keccak_f1600_ref__15__rnd = 0U;
        while (VL_GTS_III(32, 0x00000018U, __Vfunc_keccak_f1600_ref__15__rnd)) {
            __Vfunc_keccak_f1600_ref__15__c[0U] = (
                                                   (((__Vfunc_keccak_f1600_ref__15__a[0U] 
                                                      ^ __Vfunc_keccak_f1600_ref__15__a[5U]) 
                                                     ^ __Vfunc_keccak_f1600_ref__15__a[10U]) 
                                                    ^ __Vfunc_keccak_f1600_ref__15__a[15U]) 
                                                   ^ __Vfunc_keccak_f1600_ref__15__a[20U]);
            __Vfunc_keccak_f1600_ref__15__c[1U] = (
                                                   (((__Vfunc_keccak_f1600_ref__15__a[1U] 
                                                      ^ __Vfunc_keccak_f1600_ref__15__a[6U]) 
                                                     ^ __Vfunc_keccak_f1600_ref__15__a[11U]) 
                                                    ^ __Vfunc_keccak_f1600_ref__15__a[16U]) 
                                                   ^ __Vfunc_keccak_f1600_ref__15__a[21U]);
            __Vfunc_keccak_f1600_ref__15__c[2U] = (
                                                   (((__Vfunc_keccak_f1600_ref__15__a[2U] 
                                                      ^ __Vfunc_keccak_f1600_ref__15__a[7U]) 
                                                     ^ __Vfunc_keccak_f1600_ref__15__a[12U]) 
                                                    ^ __Vfunc_keccak_f1600_ref__15__a[17U]) 
                                                   ^ __Vfunc_keccak_f1600_ref__15__a[22U]);
            __Vfunc_keccak_f1600_ref__15__c[3U] = (
                                                   (((__Vfunc_keccak_f1600_ref__15__a[3U] 
                                                      ^ __Vfunc_keccak_f1600_ref__15__a[8U]) 
                                                     ^ __Vfunc_keccak_f1600_ref__15__a[13U]) 
                                                    ^ __Vfunc_keccak_f1600_ref__15__a[18U]) 
                                                   ^ __Vfunc_keccak_f1600_ref__15__a[23U]);
            __Vfunc_keccak_f1600_ref__15__c[4U] = (
                                                   (((__Vfunc_keccak_f1600_ref__15__a[4U] 
                                                      ^ __Vfunc_keccak_f1600_ref__15__a[9U]) 
                                                     ^ __Vfunc_keccak_f1600_ref__15__a[14U]) 
                                                    ^ __Vfunc_keccak_f1600_ref__15__a[19U]) 
                                                   ^ __Vfunc_keccak_f1600_ref__15__a[24U]);
            __Vfunc_rotl64__16__x = __Vfunc_keccak_f1600_ref__15__c[1U];
            __Vfunc_rotl64__16__Vfuncout = 0;
            __Vfunc_rotl64__16__Vfuncout = ((__Vfunc_rotl64__16__x 
                                             << 1U) 
                                            | (__Vfunc_rotl64__16__x 
                                               >> 0x0000003fU));
            __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64 
                = __Vfunc_rotl64__16__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__d[0U] = (__Vfunc_keccak_f1600_ref__15__c[4U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64);
            __Vfunc_rotl64__16__x = __Vfunc_keccak_f1600_ref__15__c[2U];
            __Vfunc_rotl64__16__Vfuncout = 0;
            __Vfunc_rotl64__16__Vfuncout = ((__Vfunc_rotl64__16__x 
                                             << 1U) 
                                            | (__Vfunc_rotl64__16__x 
                                               >> 0x0000003fU));
            __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64 
                = __Vfunc_rotl64__16__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__d[1U] = (__Vfunc_keccak_f1600_ref__15__c[0U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64);
            __Vfunc_rotl64__16__x = __Vfunc_keccak_f1600_ref__15__c[3U];
            __Vfunc_rotl64__16__Vfuncout = 0;
            __Vfunc_rotl64__16__Vfuncout = ((__Vfunc_rotl64__16__x 
                                             << 1U) 
                                            | (__Vfunc_rotl64__16__x 
                                               >> 0x0000003fU));
            __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64 
                = __Vfunc_rotl64__16__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__d[2U] = (__Vfunc_keccak_f1600_ref__15__c[1U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64);
            __Vfunc_rotl64__16__x = __Vfunc_keccak_f1600_ref__15__c[4U];
            __Vfunc_rotl64__16__Vfuncout = 0;
            __Vfunc_rotl64__16__Vfuncout = ((__Vfunc_rotl64__16__x 
                                             << 1U) 
                                            | (__Vfunc_rotl64__16__x 
                                               >> 0x0000003fU));
            __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64 
                = __Vfunc_rotl64__16__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__d[3U] = (__Vfunc_keccak_f1600_ref__15__c[2U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64);
            __Vfunc_rotl64__16__x = __Vfunc_keccak_f1600_ref__15__c[0U];
            __Vfunc_rotl64__16__Vfuncout = 0;
            __Vfunc_rotl64__16__Vfuncout = ((__Vfunc_rotl64__16__x 
                                             << 1U) 
                                            | (__Vfunc_rotl64__16__x 
                                               >> 0x0000003fU));
            __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64 
                = __Vfunc_rotl64__16__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__d[4U] = (__Vfunc_keccak_f1600_ref__15__c[3U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15____VlefCall_0__rotl64);
            __Vfunc_keccak_f1600_ref__15__a[0U] = (__Vfunc_keccak_f1600_ref__15__a[0U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[0U]);
            __Vfunc_keccak_f1600_ref__15__a[1U] = (__Vfunc_keccak_f1600_ref__15__a[1U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[1U]);
            __Vfunc_keccak_f1600_ref__15__a[2U] = (__Vfunc_keccak_f1600_ref__15__a[2U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[2U]);
            __Vfunc_keccak_f1600_ref__15__a[3U] = (__Vfunc_keccak_f1600_ref__15__a[3U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[3U]);
            __Vfunc_keccak_f1600_ref__15__a[4U] = (__Vfunc_keccak_f1600_ref__15__a[4U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[4U]);
            __Vfunc_keccak_f1600_ref__15__a[5U] = (__Vfunc_keccak_f1600_ref__15__a[5U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[0U]);
            __Vfunc_keccak_f1600_ref__15__a[6U] = (__Vfunc_keccak_f1600_ref__15__a[6U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[1U]);
            __Vfunc_keccak_f1600_ref__15__a[7U] = (__Vfunc_keccak_f1600_ref__15__a[7U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[2U]);
            __Vfunc_keccak_f1600_ref__15__a[8U] = (__Vfunc_keccak_f1600_ref__15__a[8U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[3U]);
            __Vfunc_keccak_f1600_ref__15__a[9U] = (__Vfunc_keccak_f1600_ref__15__a[9U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15__d[4U]);
            __Vfunc_keccak_f1600_ref__15__a[10U] = 
                (__Vfunc_keccak_f1600_ref__15__a[10U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[0U]);
            __Vfunc_keccak_f1600_ref__15__a[11U] = 
                (__Vfunc_keccak_f1600_ref__15__a[11U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[1U]);
            __Vfunc_keccak_f1600_ref__15__a[12U] = 
                (__Vfunc_keccak_f1600_ref__15__a[12U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[2U]);
            __Vfunc_keccak_f1600_ref__15__a[13U] = 
                (__Vfunc_keccak_f1600_ref__15__a[13U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[3U]);
            __Vfunc_keccak_f1600_ref__15__a[14U] = 
                (__Vfunc_keccak_f1600_ref__15__a[14U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[4U]);
            __Vfunc_keccak_f1600_ref__15__a[15U] = 
                (__Vfunc_keccak_f1600_ref__15__a[15U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[0U]);
            __Vfunc_keccak_f1600_ref__15__a[16U] = 
                (__Vfunc_keccak_f1600_ref__15__a[16U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[1U]);
            __Vfunc_keccak_f1600_ref__15__a[17U] = 
                (__Vfunc_keccak_f1600_ref__15__a[17U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[2U]);
            __Vfunc_keccak_f1600_ref__15__a[18U] = 
                (__Vfunc_keccak_f1600_ref__15__a[18U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[3U]);
            __Vfunc_keccak_f1600_ref__15__a[19U] = 
                (__Vfunc_keccak_f1600_ref__15__a[19U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[4U]);
            __Vfunc_keccak_f1600_ref__15__a[20U] = 
                (__Vfunc_keccak_f1600_ref__15__a[20U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[0U]);
            __Vfunc_keccak_f1600_ref__15__a[21U] = 
                (__Vfunc_keccak_f1600_ref__15__a[21U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[1U]);
            __Vfunc_keccak_f1600_ref__15__a[22U] = 
                (__Vfunc_keccak_f1600_ref__15__a[22U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[2U]);
            __Vfunc_keccak_f1600_ref__15__a[23U] = 
                (__Vfunc_keccak_f1600_ref__15__a[23U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[3U]);
            __Vfunc_keccak_f1600_ref__15__a[24U] = 
                (__Vfunc_keccak_f1600_ref__15__a[24U] 
                 ^ __Vfunc_keccak_f1600_ref__15__d[4U]);
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[0U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel26;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel26: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[0U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 1U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[1U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel27;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel27: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[10U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000003eU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[2U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel28;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel28: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[20U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000001cU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[3U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel29;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel29: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[5U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000001bU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[4U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel30;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel30: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[15U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000024U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[5U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel31;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel31: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[16U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000002cU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[6U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel32;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel32: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[1U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 6U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[7U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel33;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel33: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[11U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000037U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[8U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel34;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel34: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[21U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000014U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[9U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel35;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel35: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[6U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 3U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[10U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel36;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel36: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[7U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000000aU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[11U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel37;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel37: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[17U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000002bU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[12U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel38;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel38: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[2U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000019U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[13U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel39;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel39: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[12U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000027U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[14U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel40;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel40: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[22U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000029U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[15U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel41;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel41: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[23U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000002dU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[16U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel42;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel42: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[8U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000000fU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[17U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel43;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel43: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[18U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000015U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[18U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel44;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel44: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[3U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 8U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[19U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel45;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel45: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[13U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000012U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[20U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel46;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel46: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[14U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 2U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[21U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel47;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel47: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[24U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000003dU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[22U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel48;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel48: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[9U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x00000038U;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[23U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel49;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel49: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[19U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_rho__17__Vfuncout = 0U;
            __Vfunc_keccak_rho__17__Vfuncout = 0x0000000eU;
            __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho 
                = __Vfunc_keccak_rho__17__Vfuncout;
            __Vfunc_rotl64__18__n = __Vfunc_keccak_f1600_ref__15____VlefCall_1__keccak_rho;
            __Vfunc_rotl64__18__x = __Vfunc_keccak_f1600_ref__15__a[24U];
            {
                __Vfunc_rotl64__18__Vfuncout = 0;
                if ((0U == __Vfunc_rotl64__18__n)) {
                    __Vfunc_rotl64__18__Vfuncout = __Vfunc_rotl64__18__x;
                    goto __Vlabel50;
                }
                __Vfunc_rotl64__18__Vfuncout = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__18__x, __Vfunc_rotl64__18__n) 
                                                | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__18__x, 
                                                                ((IData)(0x00000040U) 
                                                                 - __Vfunc_rotl64__18__n)));
                __Vlabel50: ;
            }
            __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64 
                = __Vfunc_rotl64__18__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__b[4U] = __Vfunc_keccak_f1600_ref__15____VlefCall_2__rotl64;
            __Vfunc_keccak_f1600_ref__15__a[0U] = (__Vfunc_keccak_f1600_ref__15__b[0U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[1U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[2U]));
            __Vfunc_keccak_f1600_ref__15__a[1U] = (__Vfunc_keccak_f1600_ref__15__b[1U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[2U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[3U]));
            __Vfunc_keccak_f1600_ref__15__a[2U] = (__Vfunc_keccak_f1600_ref__15__b[2U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[3U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[4U]));
            __Vfunc_keccak_f1600_ref__15__a[3U] = (__Vfunc_keccak_f1600_ref__15__b[3U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[4U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[0U]));
            __Vfunc_keccak_f1600_ref__15__a[4U] = (__Vfunc_keccak_f1600_ref__15__b[4U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[0U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[1U]));
            __Vfunc_keccak_f1600_ref__15__a[5U] = (__Vfunc_keccak_f1600_ref__15__b[5U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[6U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[7U]));
            __Vfunc_keccak_f1600_ref__15__a[6U] = (__Vfunc_keccak_f1600_ref__15__b[6U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[7U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[8U]));
            __Vfunc_keccak_f1600_ref__15__a[7U] = (__Vfunc_keccak_f1600_ref__15__b[7U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[8U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[9U]));
            __Vfunc_keccak_f1600_ref__15__a[8U] = (__Vfunc_keccak_f1600_ref__15__b[8U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[9U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[5U]));
            __Vfunc_keccak_f1600_ref__15__a[9U] = (__Vfunc_keccak_f1600_ref__15__b[9U] 
                                                   ^ 
                                                   ((~ __Vfunc_keccak_f1600_ref__15__b[5U]) 
                                                    & __Vfunc_keccak_f1600_ref__15__b[6U]));
            __Vfunc_keccak_f1600_ref__15__a[10U] = 
                (__Vfunc_keccak_f1600_ref__15__b[10U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[11U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[12U]));
            __Vfunc_keccak_f1600_ref__15__a[11U] = 
                (__Vfunc_keccak_f1600_ref__15__b[11U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[12U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[13U]));
            __Vfunc_keccak_f1600_ref__15__a[12U] = 
                (__Vfunc_keccak_f1600_ref__15__b[12U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[13U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[14U]));
            __Vfunc_keccak_f1600_ref__15__a[13U] = 
                (__Vfunc_keccak_f1600_ref__15__b[13U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[14U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[10U]));
            __Vfunc_keccak_f1600_ref__15__a[14U] = 
                (__Vfunc_keccak_f1600_ref__15__b[14U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[10U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[11U]));
            __Vfunc_keccak_f1600_ref__15__a[15U] = 
                (__Vfunc_keccak_f1600_ref__15__b[15U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[16U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[17U]));
            __Vfunc_keccak_f1600_ref__15__a[16U] = 
                (__Vfunc_keccak_f1600_ref__15__b[16U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[17U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[18U]));
            __Vfunc_keccak_f1600_ref__15__a[17U] = 
                (__Vfunc_keccak_f1600_ref__15__b[17U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[18U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[19U]));
            __Vfunc_keccak_f1600_ref__15__a[18U] = 
                (__Vfunc_keccak_f1600_ref__15__b[18U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[19U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[15U]));
            __Vfunc_keccak_f1600_ref__15__a[19U] = 
                (__Vfunc_keccak_f1600_ref__15__b[19U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[15U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[16U]));
            __Vfunc_keccak_f1600_ref__15__a[20U] = 
                (__Vfunc_keccak_f1600_ref__15__b[20U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[21U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[22U]));
            __Vfunc_keccak_f1600_ref__15__a[21U] = 
                (__Vfunc_keccak_f1600_ref__15__b[21U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[22U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[23U]));
            __Vfunc_keccak_f1600_ref__15__a[22U] = 
                (__Vfunc_keccak_f1600_ref__15__b[22U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[23U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[24U]));
            __Vfunc_keccak_f1600_ref__15__a[23U] = 
                (__Vfunc_keccak_f1600_ref__15__b[23U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[24U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[20U]));
            __Vfunc_keccak_f1600_ref__15__a[24U] = 
                (__Vfunc_keccak_f1600_ref__15__b[24U] 
                 ^ ((~ __Vfunc_keccak_f1600_ref__15__b[20U]) 
                    & __Vfunc_keccak_f1600_ref__15__b[21U]));
            __Vfunc_keccak_rc__19__r = __Vfunc_keccak_f1600_ref__15__rnd;
            __Vfunc_keccak_rc__19__Vfuncout = 0;
            __Vfunc_keccak_rc__19__Vfuncout = (((((
                                                   ((((0U 
                                                       == __Vfunc_keccak_rc__19__r) 
                                                      | (1U 
                                                         == __Vfunc_keccak_rc__19__r)) 
                                                     | (2U 
                                                        == __Vfunc_keccak_rc__19__r)) 
                                                    | (3U 
                                                       == __Vfunc_keccak_rc__19__r)) 
                                                   | (4U 
                                                      == __Vfunc_keccak_rc__19__r)) 
                                                  | (5U 
                                                     == __Vfunc_keccak_rc__19__r)) 
                                                 | (6U 
                                                    == __Vfunc_keccak_rc__19__r)) 
                                                | (7U 
                                                   == __Vfunc_keccak_rc__19__r))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_keccak_rc__19__r)
                                                    ? 1ULL
                                                    : 
                                                   ((1U 
                                                     == __Vfunc_keccak_rc__19__r)
                                                     ? 0x0000000000008082ULL
                                                     : 
                                                    ((2U 
                                                      == __Vfunc_keccak_rc__19__r)
                                                      ? 0x800000000000808aULL
                                                      : 
                                                     ((3U 
                                                       == __Vfunc_keccak_rc__19__r)
                                                       ? 0x8000000080008000ULL
                                                       : 
                                                      ((4U 
                                                        == __Vfunc_keccak_rc__19__r)
                                                        ? 0x000000000000808bULL
                                                        : 
                                                       ((5U 
                                                         == __Vfunc_keccak_rc__19__r)
                                                         ? 0x0000000080000001ULL
                                                         : 
                                                        ((6U 
                                                          == __Vfunc_keccak_rc__19__r)
                                                          ? 0x8000000080008081ULL
                                                          : 0x8000000000008009ULL)))))))
                                                : (
                                                   ((((((((8U 
                                                           == __Vfunc_keccak_rc__19__r) 
                                                          | (9U 
                                                             == __Vfunc_keccak_rc__19__r)) 
                                                         | (0x0000000aU 
                                                            == __Vfunc_keccak_rc__19__r)) 
                                                        | (0x0000000bU 
                                                           == __Vfunc_keccak_rc__19__r)) 
                                                       | (0x0000000cU 
                                                          == __Vfunc_keccak_rc__19__r)) 
                                                      | (0x0000000dU 
                                                         == __Vfunc_keccak_rc__19__r)) 
                                                     | (0x0000000eU 
                                                        == __Vfunc_keccak_rc__19__r)) 
                                                    | (0x0000000fU 
                                                       == __Vfunc_keccak_rc__19__r))
                                                    ? 
                                                   ((8U 
                                                     == __Vfunc_keccak_rc__19__r)
                                                     ? 0x000000000000008aULL
                                                     : 
                                                    ((9U 
                                                      == __Vfunc_keccak_rc__19__r)
                                                      ? 0x0000000000000088ULL
                                                      : 
                                                     ((0x0000000aU 
                                                       == __Vfunc_keccak_rc__19__r)
                                                       ? 0x0000000080008009ULL
                                                       : 
                                                      ((0x0000000bU 
                                                        == __Vfunc_keccak_rc__19__r)
                                                        ? 0x000000008000000aULL
                                                        : 
                                                       ((0x0000000cU 
                                                         == __Vfunc_keccak_rc__19__r)
                                                         ? 0x000000008000808bULL
                                                         : 
                                                        ((0x0000000dU 
                                                          == __Vfunc_keccak_rc__19__r)
                                                          ? 0x800000000000008bULL
                                                          : 
                                                         ((0x0000000eU 
                                                           == __Vfunc_keccak_rc__19__r)
                                                           ? 0x8000000000008089ULL
                                                           : 0x8000000000008003ULL)))))))
                                                    : 
                                                   ((0x00000010U 
                                                     == __Vfunc_keccak_rc__19__r)
                                                     ? 0x8000000000008002ULL
                                                     : 
                                                    ((0x00000011U 
                                                      == __Vfunc_keccak_rc__19__r)
                                                      ? 0x8000000000000080ULL
                                                      : 
                                                     ((0x00000012U 
                                                       == __Vfunc_keccak_rc__19__r)
                                                       ? 0x000000000000800aULL
                                                       : 
                                                      ((0x00000013U 
                                                        == __Vfunc_keccak_rc__19__r)
                                                        ? 0x800000008000000aULL
                                                        : 
                                                       ((0x00000014U 
                                                         == __Vfunc_keccak_rc__19__r)
                                                         ? 0x8000000080008081ULL
                                                         : 
                                                        ((0x00000015U 
                                                          == __Vfunc_keccak_rc__19__r)
                                                          ? 0x8000000000008080ULL
                                                          : 
                                                         ((0x00000016U 
                                                           == __Vfunc_keccak_rc__19__r)
                                                           ? 0x0000000080000001ULL
                                                           : 0x8000000080008008ULL)))))))));
            __Vfunc_keccak_f1600_ref__15____VlefCall_3__keccak_rc 
                = __Vfunc_keccak_rc__19__Vfuncout;
            __Vfunc_keccak_f1600_ref__15__a[0U] = (__Vfunc_keccak_f1600_ref__15__a[0U] 
                                                   ^ __Vfunc_keccak_f1600_ref__15____VlefCall_3__keccak_rc);
            __Vfunc_keccak_f1600_ref__15__rnd = ((IData)(1U) 
                                                 + __Vfunc_keccak_f1600_ref__15__rnd);
        }
        VL_ASSIGN_W(1600, __Vfunc_keccak_f1600_ref__15__result, Vtb_round1_native_param__ConstPool__CONST_ha4affa7d_0);
        __Vfunc_keccak_f1600_ref__15__result[0U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[0U]);
        __Vfunc_keccak_f1600_ref__15__result[1U] = (IData)(
                                                           (__Vfunc_keccak_f1600_ref__15__a[0U] 
                                                            >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[2U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[1U]);
        __Vfunc_keccak_f1600_ref__15__result[3U] = (IData)(
                                                           (__Vfunc_keccak_f1600_ref__15__a[1U] 
                                                            >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[4U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[2U]);
        __Vfunc_keccak_f1600_ref__15__result[5U] = (IData)(
                                                           (__Vfunc_keccak_f1600_ref__15__a[2U] 
                                                            >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[6U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[3U]);
        __Vfunc_keccak_f1600_ref__15__result[7U] = (IData)(
                                                           (__Vfunc_keccak_f1600_ref__15__a[3U] 
                                                            >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[8U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[4U]);
        __Vfunc_keccak_f1600_ref__15__result[9U] = (IData)(
                                                           (__Vfunc_keccak_f1600_ref__15__a[4U] 
                                                            >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[10U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[5U]);
        __Vfunc_keccak_f1600_ref__15__result[11U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[5U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[12U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[6U]);
        __Vfunc_keccak_f1600_ref__15__result[13U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[6U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[14U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[7U]);
        __Vfunc_keccak_f1600_ref__15__result[15U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[7U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[16U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[8U]);
        __Vfunc_keccak_f1600_ref__15__result[17U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[8U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[18U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[9U]);
        __Vfunc_keccak_f1600_ref__15__result[19U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[9U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[20U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[10U]);
        __Vfunc_keccak_f1600_ref__15__result[21U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[10U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[22U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[11U]);
        __Vfunc_keccak_f1600_ref__15__result[23U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[11U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[24U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[12U]);
        __Vfunc_keccak_f1600_ref__15__result[25U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[12U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[26U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[13U]);
        __Vfunc_keccak_f1600_ref__15__result[27U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[13U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[28U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[14U]);
        __Vfunc_keccak_f1600_ref__15__result[29U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[14U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[30U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[15U]);
        __Vfunc_keccak_f1600_ref__15__result[31U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[15U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[32U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[16U]);
        __Vfunc_keccak_f1600_ref__15__result[33U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[16U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[34U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[17U]);
        __Vfunc_keccak_f1600_ref__15__result[35U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[17U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[36U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[18U]);
        __Vfunc_keccak_f1600_ref__15__result[37U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[18U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[38U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[19U]);
        __Vfunc_keccak_f1600_ref__15__result[39U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[19U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[40U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[20U]);
        __Vfunc_keccak_f1600_ref__15__result[41U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[20U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[42U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[21U]);
        __Vfunc_keccak_f1600_ref__15__result[43U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[21U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[44U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[22U]);
        __Vfunc_keccak_f1600_ref__15__result[45U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[22U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[46U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[23U]);
        __Vfunc_keccak_f1600_ref__15__result[47U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[23U] 
                                                             >> 0x00000020U));
        __Vfunc_keccak_f1600_ref__15__result[48U] = (IData)(__Vfunc_keccak_f1600_ref__15__a[24U]);
        __Vfunc_keccak_f1600_ref__15__result[49U] = (IData)(
                                                            (__Vfunc_keccak_f1600_ref__15__a[24U] 
                                                             >> 0x00000020U));
        __Vilp5 = 0U;
        while ((__Vilp5 <= 0x00000031U)) {
            __Vfunc_keccak_f1600_ref__15__Vfuncout[__Vilp5] 
                = __Vfunc_keccak_f1600_ref__15__result
                [__Vilp5];
            __Vilp5 = ((IData)(1U) + __Vilp5);
        }
        __Vilp6 = 0U;
        while ((__Vilp6 <= 0x00000031U)) {
            __Vtask_shake256__9__state[__Vilp6] = __Vfunc_keccak_f1600_ref__15__Vfuncout
                [__Vilp6];
            __Vilp6 = ((IData)(1U) + __Vilp6);
        }
        __Vtask_shake256__9__out_pos = 0U;
        while (VL_LTS_III(32, __Vtask_shake256__9__out_pos, __Vtask_shake256__9__out_len)) {
            __Vtask_shake256__9__take = (VL_GTS_III(32, 0x00000088U, 
                                                    (__Vtask_shake256__9__out_len 
                                                     - __Vtask_shake256__9__out_pos))
                                          ? (__Vtask_shake256__9__out_len 
                                             - __Vtask_shake256__9__out_pos)
                                          : 0x00000088U);
            __Vtask_shake256__9__i = 0U;
            while (VL_LTS_III(32, __Vtask_shake256__9__i, __Vtask_shake256__9__take)) {
                __Vtask_shake256__9__digest.atWrite(
                                                    (__Vtask_shake256__9__out_pos 
                                                     + __Vtask_shake256__9__i)) 
                    = ((0x063fU >= (0x000007ffU & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                        ? (0x000000ffU & (((0U == (0x0000001fU 
                                                   & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))
                                            ? 0U : 
                                           (__Vtask_shake256__9__state
                                            [(((IData)(7U) 
                                               + (0x000007ffU 
                                                  & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))) 
                                              >> 5U)] 
                                            << ((IData)(0x00000020U) 
                                                - (0x0000001fU 
                                                   & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i))))) 
                                          | (__Vtask_shake256__9__state
                                             [(0x0000003fU 
                                               & (VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i) 
                                                  >> 5U))] 
                                             >> (0x0000001fU 
                                                 & VL_MULS_III(32, (IData)(8U), __Vtask_shake256__9__i)))))
                        : 0U);
                __Vtask_shake256__9__i = ((IData)(1U) 
                                          + __Vtask_shake256__9__i);
            }
            __Vtask_shake256__9__out_pos = (__Vtask_shake256__9__out_pos 
                                            + __Vtask_shake256__9__take);
            if (VL_LTS_III(32, __Vtask_shake256__9__out_pos, __Vtask_shake256__9__out_len)) {
                __Vilp7 = 0U;
                while ((__Vilp7 <= 0x00000031U)) {
                    __Vfunc_keccak_f1600_ref__20__state_in[__Vilp7] 
                        = __Vtask_shake256__9__state
                        [__Vilp7];
                    __Vilp7 = ((IData)(1U) + __Vilp7);
                }
                VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__20__Vfuncout);
                for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
                    __Vfunc_keccak_f1600_ref__20__a[__Vi0] = 0;
                }
                for (int __Vi0 = 0; __Vi0 < 25; ++__Vi0) {
                    __Vfunc_keccak_f1600_ref__20__b[__Vi0] = 0;
                }
                for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
                    __Vfunc_keccak_f1600_ref__20__c[__Vi0] = 0;
                }
                for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
                    __Vfunc_keccak_f1600_ref__20__d[__Vi0] = 0;
                }
                VL_ZERO_W(1600, __Vfunc_keccak_f1600_ref__20__result);
                __Vfunc_keccak_f1600_ref__20__rnd = 0U;
                __Vfunc_keccak_f1600_ref__20__a[0U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[1U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[0U])));
                __Vfunc_keccak_f1600_ref__20__a[1U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[3U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[2U])));
                __Vfunc_keccak_f1600_ref__20__a[2U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[5U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[4U])));
                __Vfunc_keccak_f1600_ref__20__a[3U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[7U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[6U])));
                __Vfunc_keccak_f1600_ref__20__a[4U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[9U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[8U])));
                __Vfunc_keccak_f1600_ref__20__a[5U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[11U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[10U])));
                __Vfunc_keccak_f1600_ref__20__a[6U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[13U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[12U])));
                __Vfunc_keccak_f1600_ref__20__a[7U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[15U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[14U])));
                __Vfunc_keccak_f1600_ref__20__a[8U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[17U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[16U])));
                __Vfunc_keccak_f1600_ref__20__a[9U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[19U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[18U])));
                __Vfunc_keccak_f1600_ref__20__a[10U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[21U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[20U])));
                __Vfunc_keccak_f1600_ref__20__a[11U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[23U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[22U])));
                __Vfunc_keccak_f1600_ref__20__a[12U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[25U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[24U])));
                __Vfunc_keccak_f1600_ref__20__a[13U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[27U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[26U])));
                __Vfunc_keccak_f1600_ref__20__a[14U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[29U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[28U])));
                __Vfunc_keccak_f1600_ref__20__a[15U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[31U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[30U])));
                __Vfunc_keccak_f1600_ref__20__a[16U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[33U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[32U])));
                __Vfunc_keccak_f1600_ref__20__a[17U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[35U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[34U])));
                __Vfunc_keccak_f1600_ref__20__a[18U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[37U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[36U])));
                __Vfunc_keccak_f1600_ref__20__a[19U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[39U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[38U])));
                __Vfunc_keccak_f1600_ref__20__a[20U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[41U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[40U])));
                __Vfunc_keccak_f1600_ref__20__a[21U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[43U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[42U])));
                __Vfunc_keccak_f1600_ref__20__a[22U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[45U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[44U])));
                __Vfunc_keccak_f1600_ref__20__a[23U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[47U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[46U])));
                __Vfunc_keccak_f1600_ref__20__a[24U] 
                    = (((QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[49U])) 
                        << 0x00000020U) | (QData)((IData)(__Vfunc_keccak_f1600_ref__20__state_in[48U])));
                __Vfunc_keccak_f1600_ref__20__rnd = 0U;
                while (VL_GTS_III(32, 0x00000018U, __Vfunc_keccak_f1600_ref__20__rnd)) {
                    __Vfunc_keccak_f1600_ref__20__c[0U] 
                        = ((((__Vfunc_keccak_f1600_ref__20__a[0U] 
                              ^ __Vfunc_keccak_f1600_ref__20__a[5U]) 
                             ^ __Vfunc_keccak_f1600_ref__20__a[10U]) 
                            ^ __Vfunc_keccak_f1600_ref__20__a[15U]) 
                           ^ __Vfunc_keccak_f1600_ref__20__a[20U]);
                    __Vfunc_keccak_f1600_ref__20__c[1U] 
                        = ((((__Vfunc_keccak_f1600_ref__20__a[1U] 
                              ^ __Vfunc_keccak_f1600_ref__20__a[6U]) 
                             ^ __Vfunc_keccak_f1600_ref__20__a[11U]) 
                            ^ __Vfunc_keccak_f1600_ref__20__a[16U]) 
                           ^ __Vfunc_keccak_f1600_ref__20__a[21U]);
                    __Vfunc_keccak_f1600_ref__20__c[2U] 
                        = ((((__Vfunc_keccak_f1600_ref__20__a[2U] 
                              ^ __Vfunc_keccak_f1600_ref__20__a[7U]) 
                             ^ __Vfunc_keccak_f1600_ref__20__a[12U]) 
                            ^ __Vfunc_keccak_f1600_ref__20__a[17U]) 
                           ^ __Vfunc_keccak_f1600_ref__20__a[22U]);
                    __Vfunc_keccak_f1600_ref__20__c[3U] 
                        = ((((__Vfunc_keccak_f1600_ref__20__a[3U] 
                              ^ __Vfunc_keccak_f1600_ref__20__a[8U]) 
                             ^ __Vfunc_keccak_f1600_ref__20__a[13U]) 
                            ^ __Vfunc_keccak_f1600_ref__20__a[18U]) 
                           ^ __Vfunc_keccak_f1600_ref__20__a[23U]);
                    __Vfunc_keccak_f1600_ref__20__c[4U] 
                        = ((((__Vfunc_keccak_f1600_ref__20__a[4U] 
                              ^ __Vfunc_keccak_f1600_ref__20__a[9U]) 
                             ^ __Vfunc_keccak_f1600_ref__20__a[14U]) 
                            ^ __Vfunc_keccak_f1600_ref__20__a[19U]) 
                           ^ __Vfunc_keccak_f1600_ref__20__a[24U]);
                    __Vfunc_rotl64__21__x = __Vfunc_keccak_f1600_ref__20__c[1U];
                    __Vfunc_rotl64__21__Vfuncout = 0;
                    __Vfunc_rotl64__21__Vfuncout = 
                        ((__Vfunc_rotl64__21__x << 1U) 
                         | (__Vfunc_rotl64__21__x >> 0x0000003fU));
                    __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64 
                        = __Vfunc_rotl64__21__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__d[0U] 
                        = (__Vfunc_keccak_f1600_ref__20__c[4U] 
                           ^ __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64);
                    __Vfunc_rotl64__21__x = __Vfunc_keccak_f1600_ref__20__c[2U];
                    __Vfunc_rotl64__21__Vfuncout = 0;
                    __Vfunc_rotl64__21__Vfuncout = 
                        ((__Vfunc_rotl64__21__x << 1U) 
                         | (__Vfunc_rotl64__21__x >> 0x0000003fU));
                    __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64 
                        = __Vfunc_rotl64__21__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__d[1U] 
                        = (__Vfunc_keccak_f1600_ref__20__c[0U] 
                           ^ __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64);
                    __Vfunc_rotl64__21__x = __Vfunc_keccak_f1600_ref__20__c[3U];
                    __Vfunc_rotl64__21__Vfuncout = 0;
                    __Vfunc_rotl64__21__Vfuncout = 
                        ((__Vfunc_rotl64__21__x << 1U) 
                         | (__Vfunc_rotl64__21__x >> 0x0000003fU));
                    __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64 
                        = __Vfunc_rotl64__21__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__d[2U] 
                        = (__Vfunc_keccak_f1600_ref__20__c[1U] 
                           ^ __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64);
                    __Vfunc_rotl64__21__x = __Vfunc_keccak_f1600_ref__20__c[4U];
                    __Vfunc_rotl64__21__Vfuncout = 0;
                    __Vfunc_rotl64__21__Vfuncout = 
                        ((__Vfunc_rotl64__21__x << 1U) 
                         | (__Vfunc_rotl64__21__x >> 0x0000003fU));
                    __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64 
                        = __Vfunc_rotl64__21__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__d[3U] 
                        = (__Vfunc_keccak_f1600_ref__20__c[2U] 
                           ^ __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64);
                    __Vfunc_rotl64__21__x = __Vfunc_keccak_f1600_ref__20__c[0U];
                    __Vfunc_rotl64__21__Vfuncout = 0;
                    __Vfunc_rotl64__21__Vfuncout = 
                        ((__Vfunc_rotl64__21__x << 1U) 
                         | (__Vfunc_rotl64__21__x >> 0x0000003fU));
                    __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64 
                        = __Vfunc_rotl64__21__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__d[4U] 
                        = (__Vfunc_keccak_f1600_ref__20__c[3U] 
                           ^ __Vfunc_keccak_f1600_ref__20____VlefCall_0__rotl64);
                    __Vfunc_keccak_f1600_ref__20__a[0U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[0U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[0U]);
                    __Vfunc_keccak_f1600_ref__20__a[1U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[1U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[1U]);
                    __Vfunc_keccak_f1600_ref__20__a[2U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[2U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[2U]);
                    __Vfunc_keccak_f1600_ref__20__a[3U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[3U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[3U]);
                    __Vfunc_keccak_f1600_ref__20__a[4U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[4U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[4U]);
                    __Vfunc_keccak_f1600_ref__20__a[5U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[5U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[0U]);
                    __Vfunc_keccak_f1600_ref__20__a[6U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[6U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[1U]);
                    __Vfunc_keccak_f1600_ref__20__a[7U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[7U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[2U]);
                    __Vfunc_keccak_f1600_ref__20__a[8U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[8U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[3U]);
                    __Vfunc_keccak_f1600_ref__20__a[9U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[9U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[4U]);
                    __Vfunc_keccak_f1600_ref__20__a[10U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[10U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[0U]);
                    __Vfunc_keccak_f1600_ref__20__a[11U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[11U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[1U]);
                    __Vfunc_keccak_f1600_ref__20__a[12U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[12U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[2U]);
                    __Vfunc_keccak_f1600_ref__20__a[13U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[13U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[3U]);
                    __Vfunc_keccak_f1600_ref__20__a[14U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[14U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[4U]);
                    __Vfunc_keccak_f1600_ref__20__a[15U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[15U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[0U]);
                    __Vfunc_keccak_f1600_ref__20__a[16U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[16U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[1U]);
                    __Vfunc_keccak_f1600_ref__20__a[17U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[17U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[2U]);
                    __Vfunc_keccak_f1600_ref__20__a[18U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[18U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[3U]);
                    __Vfunc_keccak_f1600_ref__20__a[19U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[19U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[4U]);
                    __Vfunc_keccak_f1600_ref__20__a[20U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[20U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[0U]);
                    __Vfunc_keccak_f1600_ref__20__a[21U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[21U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[1U]);
                    __Vfunc_keccak_f1600_ref__20__a[22U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[22U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[2U]);
                    __Vfunc_keccak_f1600_ref__20__a[23U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[23U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[3U]);
                    __Vfunc_keccak_f1600_ref__20__a[24U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[24U] 
                           ^ __Vfunc_keccak_f1600_ref__20__d[4U]);
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[0U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel51;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel51: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[0U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 1U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[1U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel52;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel52: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[10U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000003eU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[2U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel53;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel53: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[20U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000001cU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[3U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel54;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel54: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[5U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000001bU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[4U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel55;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel55: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[15U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000024U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[5U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel56;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel56: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[16U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000002cU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[6U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel57;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel57: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[1U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 6U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[7U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel58;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel58: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[11U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000037U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[8U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel59;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel59: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[21U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000014U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[9U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel60;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel60: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[6U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 3U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[10U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel61;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel61: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[7U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000000aU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[11U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel62;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel62: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[17U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000002bU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[12U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel63;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel63: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[2U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000019U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[13U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel64;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel64: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[12U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000027U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[14U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel65;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel65: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[22U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000029U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[15U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel66;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel66: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[23U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000002dU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[16U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel67;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel67: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[8U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000000fU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[17U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel68;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel68: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[18U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000015U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[18U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel69;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel69: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[3U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 8U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[19U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel70;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel70: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[13U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000012U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[20U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel71;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel71: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[14U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 2U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[21U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel72;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel72: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[24U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000003dU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[22U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel73;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel73: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[9U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x00000038U;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[23U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel74;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel74: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[19U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_rho__22__Vfuncout = 0U;
                    __Vfunc_keccak_rho__22__Vfuncout = 0x0000000eU;
                    __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho 
                        = __Vfunc_keccak_rho__22__Vfuncout;
                    __Vfunc_rotl64__23__n = __Vfunc_keccak_f1600_ref__20____VlefCall_1__keccak_rho;
                    __Vfunc_rotl64__23__x = __Vfunc_keccak_f1600_ref__20__a[24U];
                    {
                        __Vfunc_rotl64__23__Vfuncout = 0;
                        if ((0U == __Vfunc_rotl64__23__n)) {
                            __Vfunc_rotl64__23__Vfuncout 
                                = __Vfunc_rotl64__23__x;
                            goto __Vlabel75;
                        }
                        __Vfunc_rotl64__23__Vfuncout 
                            = (VL_SHIFTL_QQI(64,64,32, __Vfunc_rotl64__23__x, __Vfunc_rotl64__23__n) 
                               | VL_SHIFTR_QQI(64,64,32, __Vfunc_rotl64__23__x, 
                                               ((IData)(0x00000040U) 
                                                - __Vfunc_rotl64__23__n)));
                        __Vlabel75: ;
                    }
                    __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64 
                        = __Vfunc_rotl64__23__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__b[4U] 
                        = __Vfunc_keccak_f1600_ref__20____VlefCall_2__rotl64;
                    __Vfunc_keccak_f1600_ref__20__a[0U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[0U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[1U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[2U]));
                    __Vfunc_keccak_f1600_ref__20__a[1U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[1U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[2U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[3U]));
                    __Vfunc_keccak_f1600_ref__20__a[2U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[2U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[3U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[4U]));
                    __Vfunc_keccak_f1600_ref__20__a[3U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[3U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[4U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[0U]));
                    __Vfunc_keccak_f1600_ref__20__a[4U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[4U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[0U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[1U]));
                    __Vfunc_keccak_f1600_ref__20__a[5U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[5U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[6U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[7U]));
                    __Vfunc_keccak_f1600_ref__20__a[6U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[6U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[7U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[8U]));
                    __Vfunc_keccak_f1600_ref__20__a[7U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[7U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[8U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[9U]));
                    __Vfunc_keccak_f1600_ref__20__a[8U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[8U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[9U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[5U]));
                    __Vfunc_keccak_f1600_ref__20__a[9U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[9U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[5U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[6U]));
                    __Vfunc_keccak_f1600_ref__20__a[10U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[10U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[11U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[12U]));
                    __Vfunc_keccak_f1600_ref__20__a[11U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[11U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[12U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[13U]));
                    __Vfunc_keccak_f1600_ref__20__a[12U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[12U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[13U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[14U]));
                    __Vfunc_keccak_f1600_ref__20__a[13U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[13U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[14U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[10U]));
                    __Vfunc_keccak_f1600_ref__20__a[14U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[14U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[10U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[11U]));
                    __Vfunc_keccak_f1600_ref__20__a[15U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[15U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[16U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[17U]));
                    __Vfunc_keccak_f1600_ref__20__a[16U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[16U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[17U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[18U]));
                    __Vfunc_keccak_f1600_ref__20__a[17U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[17U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[18U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[19U]));
                    __Vfunc_keccak_f1600_ref__20__a[18U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[18U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[19U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[15U]));
                    __Vfunc_keccak_f1600_ref__20__a[19U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[19U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[15U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[16U]));
                    __Vfunc_keccak_f1600_ref__20__a[20U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[20U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[21U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[22U]));
                    __Vfunc_keccak_f1600_ref__20__a[21U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[21U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[22U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[23U]));
                    __Vfunc_keccak_f1600_ref__20__a[22U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[22U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[23U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[24U]));
                    __Vfunc_keccak_f1600_ref__20__a[23U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[23U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[24U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[20U]));
                    __Vfunc_keccak_f1600_ref__20__a[24U] 
                        = (__Vfunc_keccak_f1600_ref__20__b[24U] 
                           ^ ((~ __Vfunc_keccak_f1600_ref__20__b[20U]) 
                              & __Vfunc_keccak_f1600_ref__20__b[21U]));
                    __Vfunc_keccak_rc__24__r = __Vfunc_keccak_f1600_ref__20__rnd;
                    __Vfunc_keccak_rc__24__Vfuncout = 0;
                    __Vfunc_keccak_rc__24__Vfuncout 
                        = (((((((((0U == __Vfunc_keccak_rc__24__r) 
                                  | (1U == __Vfunc_keccak_rc__24__r)) 
                                 | (2U == __Vfunc_keccak_rc__24__r)) 
                                | (3U == __Vfunc_keccak_rc__24__r)) 
                               | (4U == __Vfunc_keccak_rc__24__r)) 
                              | (5U == __Vfunc_keccak_rc__24__r)) 
                             | (6U == __Vfunc_keccak_rc__24__r)) 
                            | (7U == __Vfunc_keccak_rc__24__r))
                            ? ((0U == __Vfunc_keccak_rc__24__r)
                                ? 1ULL : ((1U == __Vfunc_keccak_rc__24__r)
                                           ? 0x0000000000008082ULL
                                           : ((2U == __Vfunc_keccak_rc__24__r)
                                               ? 0x800000000000808aULL
                                               : ((3U 
                                                   == __Vfunc_keccak_rc__24__r)
                                                   ? 0x8000000080008000ULL
                                                   : 
                                                  ((4U 
                                                    == __Vfunc_keccak_rc__24__r)
                                                    ? 0x000000000000808bULL
                                                    : 
                                                   ((5U 
                                                     == __Vfunc_keccak_rc__24__r)
                                                     ? 0x0000000080000001ULL
                                                     : 
                                                    ((6U 
                                                      == __Vfunc_keccak_rc__24__r)
                                                      ? 0x8000000080008081ULL
                                                      : 0x8000000000008009ULL)))))))
                            : (((((((((8U == __Vfunc_keccak_rc__24__r) 
                                      | (9U == __Vfunc_keccak_rc__24__r)) 
                                     | (0x0000000aU 
                                        == __Vfunc_keccak_rc__24__r)) 
                                    | (0x0000000bU 
                                       == __Vfunc_keccak_rc__24__r)) 
                                   | (0x0000000cU == __Vfunc_keccak_rc__24__r)) 
                                  | (0x0000000dU == __Vfunc_keccak_rc__24__r)) 
                                 | (0x0000000eU == __Vfunc_keccak_rc__24__r)) 
                                | (0x0000000fU == __Vfunc_keccak_rc__24__r))
                                ? ((8U == __Vfunc_keccak_rc__24__r)
                                    ? 0x000000000000008aULL
                                    : ((9U == __Vfunc_keccak_rc__24__r)
                                        ? 0x0000000000000088ULL
                                        : ((0x0000000aU 
                                            == __Vfunc_keccak_rc__24__r)
                                            ? 0x0000000080008009ULL
                                            : ((0x0000000bU 
                                                == __Vfunc_keccak_rc__24__r)
                                                ? 0x000000008000000aULL
                                                : (
                                                   (0x0000000cU 
                                                    == __Vfunc_keccak_rc__24__r)
                                                    ? 0x000000008000808bULL
                                                    : 
                                                   ((0x0000000dU 
                                                     == __Vfunc_keccak_rc__24__r)
                                                     ? 0x800000000000008bULL
                                                     : 
                                                    ((0x0000000eU 
                                                      == __Vfunc_keccak_rc__24__r)
                                                      ? 0x8000000000008089ULL
                                                      : 0x8000000000008003ULL)))))))
                                : ((0x00000010U == __Vfunc_keccak_rc__24__r)
                                    ? 0x8000000000008002ULL
                                    : ((0x00000011U 
                                        == __Vfunc_keccak_rc__24__r)
                                        ? 0x8000000000000080ULL
                                        : ((0x00000012U 
                                            == __Vfunc_keccak_rc__24__r)
                                            ? 0x000000000000800aULL
                                            : ((0x00000013U 
                                                == __Vfunc_keccak_rc__24__r)
                                                ? 0x800000008000000aULL
                                                : (
                                                   (0x00000014U 
                                                    == __Vfunc_keccak_rc__24__r)
                                                    ? 0x8000000080008081ULL
                                                    : 
                                                   ((0x00000015U 
                                                     == __Vfunc_keccak_rc__24__r)
                                                     ? 0x8000000000008080ULL
                                                     : 
                                                    ((0x00000016U 
                                                      == __Vfunc_keccak_rc__24__r)
                                                      ? 0x0000000080000001ULL
                                                      : 0x8000000080008008ULL)))))))));
                    __Vfunc_keccak_f1600_ref__20____VlefCall_3__keccak_rc 
                        = __Vfunc_keccak_rc__24__Vfuncout;
                    __Vfunc_keccak_f1600_ref__20__a[0U] 
                        = (__Vfunc_keccak_f1600_ref__20__a[0U] 
                           ^ __Vfunc_keccak_f1600_ref__20____VlefCall_3__keccak_rc);
                    __Vfunc_keccak_f1600_ref__20__rnd 
                        = ((IData)(1U) + __Vfunc_keccak_f1600_ref__20__rnd);
                }
                VL_ASSIGN_W(1600, __Vfunc_keccak_f1600_ref__20__result, Vtb_round1_native_param__ConstPool__CONST_ha4affa7d_0);
                __Vfunc_keccak_f1600_ref__20__result[0U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[0U]);
                __Vfunc_keccak_f1600_ref__20__result[1U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[0U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[2U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[1U]);
                __Vfunc_keccak_f1600_ref__20__result[3U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[1U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[4U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[2U]);
                __Vfunc_keccak_f1600_ref__20__result[5U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[2U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[6U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[3U]);
                __Vfunc_keccak_f1600_ref__20__result[7U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[3U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[8U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[4U]);
                __Vfunc_keccak_f1600_ref__20__result[9U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[4U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[10U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[5U]);
                __Vfunc_keccak_f1600_ref__20__result[11U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[5U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[12U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[6U]);
                __Vfunc_keccak_f1600_ref__20__result[13U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[6U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[14U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[7U]);
                __Vfunc_keccak_f1600_ref__20__result[15U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[7U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[16U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[8U]);
                __Vfunc_keccak_f1600_ref__20__result[17U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[8U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[18U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[9U]);
                __Vfunc_keccak_f1600_ref__20__result[19U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[9U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[20U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[10U]);
                __Vfunc_keccak_f1600_ref__20__result[21U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[10U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[22U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[11U]);
                __Vfunc_keccak_f1600_ref__20__result[23U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[11U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[24U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[12U]);
                __Vfunc_keccak_f1600_ref__20__result[25U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[12U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[26U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[13U]);
                __Vfunc_keccak_f1600_ref__20__result[27U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[13U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[28U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[14U]);
                __Vfunc_keccak_f1600_ref__20__result[29U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[14U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[30U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[15U]);
                __Vfunc_keccak_f1600_ref__20__result[31U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[15U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[32U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[16U]);
                __Vfunc_keccak_f1600_ref__20__result[33U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[16U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[34U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[17U]);
                __Vfunc_keccak_f1600_ref__20__result[35U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[17U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[36U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[18U]);
                __Vfunc_keccak_f1600_ref__20__result[37U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[18U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[38U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[19U]);
                __Vfunc_keccak_f1600_ref__20__result[39U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[19U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[40U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[20U]);
                __Vfunc_keccak_f1600_ref__20__result[41U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[20U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[42U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[21U]);
                __Vfunc_keccak_f1600_ref__20__result[43U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[21U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[44U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[22U]);
                __Vfunc_keccak_f1600_ref__20__result[45U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[22U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[46U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[23U]);
                __Vfunc_keccak_f1600_ref__20__result[47U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[23U] 
                               >> 0x00000020U));
                __Vfunc_keccak_f1600_ref__20__result[48U] 
                    = (IData)(__Vfunc_keccak_f1600_ref__20__a[24U]);
                __Vfunc_keccak_f1600_ref__20__result[49U] 
                    = (IData)((__Vfunc_keccak_f1600_ref__20__a[24U] 
                               >> 0x00000020U));
                __Vilp8 = 0U;
                while ((__Vilp8 <= 0x00000031U)) {
                    __Vfunc_keccak_f1600_ref__20__Vfuncout[__Vilp8] 
                        = __Vfunc_keccak_f1600_ref__20__result
                        [__Vilp8];
                    __Vilp8 = ((IData)(1U) + __Vilp8);
                }
                __Vilp9 = 0U;
                while ((__Vilp9 <= 0x00000031U)) {
                    __Vtask_shake256__9__state[__Vilp9] 
                        = __Vfunc_keccak_f1600_ref__20__Vfuncout
                        [__Vilp9];
                    __Vilp9 = ((IData)(1U) + __Vilp9);
                }
            }
        }
        __Vtask_mayo_keypair_from_seed__3__expanded 
            = __Vtask_shake256__9__digest;
        __Vtask_mayo_keypair_from_seed__3__seed_pk.renew(__Vtask_mayo_keypair_from_seed__3__pk_seed_bytes);
        __Vtask_mayo_keypair_from_seed__3__i = 0U;
        while (VL_LTS_III(32, __Vtask_mayo_keypair_from_seed__3__i, __Vtask_mayo_keypair_from_seed__3__pk_seed_bytes)) {
            __Vtask_mayo_keypair_from_seed__3__seed_pk.atWrite(__Vtask_mayo_keypair_from_seed__3__i) 
                = __Vtask_mayo_keypair_from_seed__3__expanded.at(__Vtask_mayo_keypair_from_seed__3__i);
            __Vtask_mayo_keypair_from_seed__3__i = 
                ((IData)(1U) + __Vtask_mayo_keypair_from_seed__3__i);
        }
        __Vfunc_mayo_v__25__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_v__25__Vfuncout = 0U;
        __Vfunc_mayo_n__26__p = __Vfunc_mayo_v__25__p;
        __Vfunc_mayo_n__26__Vfuncout = 0U;
        __Vfunc_mayo_n__26__Vfuncout = ((1U == __Vfunc_mayo_n__26__p)
                                         ? 0x00000042U
                                         : ((2U == __Vfunc_mayo_n__26__p)
                                             ? 0x0000004eU
                                             : ((3U 
                                                 == __Vfunc_mayo_n__26__p)
                                                 ? 0x00000063U
                                                 : 
                                                ((5U 
                                                  == __Vfunc_mayo_n__26__p)
                                                  ? 0x00000085U
                                                  : 0U))));
        __Vfunc_mayo_v__25____VlefCall_0__mayo_n = __Vfunc_mayo_n__26__Vfuncout;
        __Vfunc_mayo_o__27__p = __Vfunc_mayo_v__25__p;
        __Vfunc_mayo_o__27__Vfuncout = 0U;
        __Vfunc_mayo_o__27__Vfuncout = ((1U == __Vfunc_mayo_o__27__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__27__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__27__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__27__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vfunc_mayo_v__25____VlefCall_1__mayo_o = __Vfunc_mayo_o__27__Vfuncout;
        __Vfunc_mayo_v__25__Vfuncout = (__Vfunc_mayo_v__25____VlefCall_0__mayo_n 
                                        - __Vfunc_mayo_v__25____VlefCall_1__mayo_o);
        __Vtask_mayo_keypair_from_seed__3____VlefCall_3__mayo_v 
            = __Vfunc_mayo_v__25__Vfuncout;
        __Vfunc_mayo_o__28__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_o__28__Vfuncout = 0U;
        __Vfunc_mayo_o__28__Vfuncout = ((1U == __Vfunc_mayo_o__28__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__28__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__28__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__28__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_4__mayo_o 
            = __Vfunc_mayo_o__28__Vfuncout;
        __Vtask_decode_slice__29__count = (__Vtask_mayo_keypair_from_seed__3____VlefCall_3__mayo_v 
                                           * __Vtask_mayo_keypair_from_seed__3____VlefCall_4__mayo_o);
        __Vtask_decode_slice__29__offset = __Vtask_mayo_keypair_from_seed__3__pk_seed_bytes;
        __Vtask_decode_slice__29__packed_data = __Vtask_mayo_keypair_from_seed__3__expanded;
        __Vtask_decode_slice__29__decoded.clear();
        __Vtask_decode_slice__29__decoded.atDefault() = 0;
        __Vtask_decode_slice__29__i = 0U;
        __Vtask_decode_slice__29__decoded.renew(__Vtask_decode_slice__29__count);
        __Vtask_decode_slice__29__i = 0U;
        while (VL_LTS_III(32, __Vtask_decode_slice__29__i, __Vtask_decode_slice__29__count)) {
            __Vtask_decode_slice__29__decoded.atWrite(__Vtask_decode_slice__29__i) 
                = (0x0000000fU & VL_SHIFTR_III(4,8,32, __Vtask_decode_slice__29__packed_data.at(
                                                                                (__Vtask_decode_slice__29__offset 
                                                                                + 
                                                                                (__Vtask_decode_slice__29__i 
                                                                                >> 1U))), 
                                               VL_MULS_III(32, (IData)(4U), 
                                                           VL_MODDIVS_III(32, __Vtask_decode_slice__29__i, (IData)(2U)))));
            __Vtask_decode_slice__29__i = ((IData)(1U) 
                                           + __Vtask_decode_slice__29__i);
        }
        __Vtask_mayo_keypair_from_seed__3__oil = __Vtask_decode_slice__29__decoded;
        __Vtask_expand_p1_p2__30__seed_pk = __Vtask_mayo_keypair_from_seed__3__seed_pk;
        __Vtask_expand_p1_p2__30__parameter_set = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vtask_expand_p1_p2__30__p1.clear();
        __Vtask_expand_p1_p2__30__p1.atDefault() = 0;
        __Vtask_expand_p1_p2__30__p2.clear();
        __Vtask_expand_p1_p2__30__p2.atDefault() = 0;
        __Vtask_expand_p1_p2__30__stream.clear();
        __Vtask_expand_p1_p2__30__stream.atDefault() = 0;
        __Vtask_expand_p1_p2__30__m = 0U;
        __Vtask_expand_p1_p2__30__v = 0U;
        __Vtask_expand_p1_p2__30__o = 0U;
        __Vtask_expand_p1_p2__30__p1_vecs = 0U;
        __Vtask_expand_p1_p2__30__p2_vecs = 0U;
        __Vfunc_mayo_m__31__p = __Vtask_expand_p1_p2__30__parameter_set;
        __Vfunc_mayo_m__31__Vfuncout = 0U;
        __Vfunc_mayo_m__31__Vfuncout = (((1U == __Vfunc_mayo_m__31__p) 
                                         || (2U == __Vfunc_mayo_m__31__p))
                                         ? 0x00000040U
                                         : ((3U == __Vfunc_mayo_m__31__p)
                                             ? 0x00000060U
                                             : ((5U 
                                                 == __Vfunc_mayo_m__31__p)
                                                 ? 0x00000080U
                                                 : 0U)));
        __Vtask_expand_p1_p2__30__m = __Vfunc_mayo_m__31__Vfuncout;
        __Vfunc_mayo_v__32__p = __Vtask_expand_p1_p2__30__parameter_set;
        __Vfunc_mayo_v__32__Vfuncout = 0U;
        __Vfunc_mayo_n__33__p = __Vfunc_mayo_v__32__p;
        __Vfunc_mayo_n__33__Vfuncout = 0U;
        __Vfunc_mayo_n__33__Vfuncout = ((1U == __Vfunc_mayo_n__33__p)
                                         ? 0x00000042U
                                         : ((2U == __Vfunc_mayo_n__33__p)
                                             ? 0x0000004eU
                                             : ((3U 
                                                 == __Vfunc_mayo_n__33__p)
                                                 ? 0x00000063U
                                                 : 
                                                ((5U 
                                                  == __Vfunc_mayo_n__33__p)
                                                  ? 0x00000085U
                                                  : 0U))));
        __Vfunc_mayo_v__32____VlefCall_0__mayo_n = __Vfunc_mayo_n__33__Vfuncout;
        __Vfunc_mayo_o__34__p = __Vfunc_mayo_v__32__p;
        __Vfunc_mayo_o__34__Vfuncout = 0U;
        __Vfunc_mayo_o__34__Vfuncout = ((1U == __Vfunc_mayo_o__34__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__34__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__34__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__34__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vfunc_mayo_v__32____VlefCall_1__mayo_o = __Vfunc_mayo_o__34__Vfuncout;
        __Vfunc_mayo_v__32__Vfuncout = (__Vfunc_mayo_v__32____VlefCall_0__mayo_n 
                                        - __Vfunc_mayo_v__32____VlefCall_1__mayo_o);
        __Vtask_expand_p1_p2__30__v = __Vfunc_mayo_v__32__Vfuncout;
        __Vfunc_mayo_o__35__p = __Vtask_expand_p1_p2__30__parameter_set;
        __Vfunc_mayo_o__35__Vfuncout = 0U;
        __Vfunc_mayo_o__35__Vfuncout = ((1U == __Vfunc_mayo_o__35__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__35__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__35__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__35__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vtask_expand_p1_p2__30__o = __Vfunc_mayo_o__35__Vfuncout;
        __Vtask_expand_p1_p2__30__p1_vecs = VL_DIVS_III(32, 
                                                        VL_MULS_III(32, __Vtask_expand_p1_p2__30__v, 
                                                                    ((IData)(1U) 
                                                                     + __Vtask_expand_p1_p2__30__v)), (IData)(2U));
        __Vtask_expand_p1_p2__30__p2_vecs = VL_MULS_III(32, __Vtask_expand_p1_p2__30__v, __Vtask_expand_p1_p2__30__o);
        __Vfunc_mayo_p1_bytes__36__p = __Vtask_expand_p1_p2__30__parameter_set;
        __Vfunc_mayo_p1_bytes__36__Vfuncout = 0U;
        __Vfunc_mayo_p1_bytes__36__Vfuncout = ((1U 
                                                == __Vfunc_mayo_p1_bytes__36__p)
                                                ? 0x0000d5e0U
                                                : (
                                                   (2U 
                                                    == __Vfunc_mayo_p1_bytes__36__p)
                                                    ? 0x0000e4c0U
                                                    : 
                                                   ((3U 
                                                     == __Vfunc_mayo_p1_bytes__36__p)
                                                     ? 0x0002eef0U
                                                     : 
                                                    ((5U 
                                                      == __Vfunc_mayo_p1_bytes__36__p)
                                                      ? 0x00073540U
                                                      : 0U))));
        __Vtask_expand_p1_p2__30____VlefCall_0__mayo_p1_bytes 
            = __Vfunc_mayo_p1_bytes__36__Vfuncout;
        __Vfunc_mayo_p2_bytes__37__p = __Vtask_expand_p1_p2__30__parameter_set;
        __Vfunc_mayo_p2_bytes__37__Vfuncout = 0U;
        __Vfunc_mayo_p2_bytes__37__Vfuncout = ((1U 
                                                == __Vfunc_mayo_p2_bytes__37__p)
                                                ? 0x00003a00U
                                                : (
                                                   (2U 
                                                    == __Vfunc_mayo_p2_bytes__37__p)
                                                    ? 0x00008700U
                                                    : 
                                                   ((3U 
                                                     == __Vfunc_mayo_p2_bytes__37__p)
                                                     ? 0x0000a6e0U
                                                     : 
                                                    ((5U 
                                                      == __Vfunc_mayo_p2_bytes__37__p)
                                                      ? 0x00016b00U
                                                      : 0U))));
        __Vtask_expand_p1_p2__30____VlefCall_1__mayo_p2_bytes 
            = __Vfunc_mayo_p2_bytes__37__Vfuncout;
        __Vtask_aes128_ctr__38__out_len = (__Vtask_expand_p1_p2__30____VlefCall_0__mayo_p1_bytes 
                                           + __Vtask_expand_p1_p2__30____VlefCall_1__mayo_p2_bytes);
        __Vtask_aes128_ctr__38__key = __Vtask_expand_p1_p2__30__seed_pk;
        __Vtask_aes128_ctr__38__stream.clear();
        __Vtask_aes128_ctr__38__stream.atDefault() = 0;
        __Vtask_aes128_ctr__38__round_key.clear();
        __Vtask_aes128_ctr__38__round_key.atDefault() = 0;
        VL_ZERO_W(128, __Vtask_aes128_ctr__38__encrypted_counter);
        __Vtask_aes128_ctr__38__pos = 0U;
        __Vtask_aes128_ctr__38__i = 0U;
        __Vtask_aes128_ctr__38__value = 0U;
        __Vtask_aes128_expand_key__39__key = __Vtask_aes128_ctr__38__key;
        __Vtask_aes128_expand_key__39__round_key.clear();
        __Vtask_aes128_expand_key__39__round_key.atDefault() = 0;
        for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
            __Vtask_aes128_expand_key__39__temp[__Vi0] = 0;
        }
        __Vtask_aes128_expand_key__39__rcon = 0U;
        __Vtask_aes128_expand_key__39__generated = 0U;
        __Vtask_aes128_expand_key__39__round_key.renew(0x000000b0U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(0U) 
            = __Vtask_aes128_expand_key__39__key.at(0U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(1U) 
            = __Vtask_aes128_expand_key__39__key.at(1U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(2U) 
            = __Vtask_aes128_expand_key__39__key.at(2U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(3U) 
            = __Vtask_aes128_expand_key__39__key.at(3U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(4U) 
            = __Vtask_aes128_expand_key__39__key.at(4U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(5U) 
            = __Vtask_aes128_expand_key__39__key.at(5U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(6U) 
            = __Vtask_aes128_expand_key__39__key.at(6U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(7U) 
            = __Vtask_aes128_expand_key__39__key.at(7U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(8U) 
            = __Vtask_aes128_expand_key__39__key.at(8U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(9U) 
            = __Vtask_aes128_expand_key__39__key.at(9U);
        __Vtask_aes128_expand_key__39__round_key.atWrite(0x0000000aU) 
            = __Vtask_aes128_expand_key__39__key.at(0x0000000aU);
        __Vtask_aes128_expand_key__39__round_key.atWrite(0x0000000bU) 
            = __Vtask_aes128_expand_key__39__key.at(0x0000000bU);
        __Vtask_aes128_expand_key__39__round_key.atWrite(0x0000000cU) 
            = __Vtask_aes128_expand_key__39__key.at(0x0000000cU);
        __Vtask_aes128_expand_key__39__round_key.atWrite(0x0000000dU) 
            = __Vtask_aes128_expand_key__39__key.at(0x0000000dU);
        __Vtask_aes128_expand_key__39__round_key.atWrite(0x0000000eU) 
            = __Vtask_aes128_expand_key__39__key.at(0x0000000eU);
        __Vtask_aes128_expand_key__39__round_key.atWrite(0x0000000fU) 
            = __Vtask_aes128_expand_key__39__key.at(0x0000000fU);
        __Vtask_aes128_expand_key__39__generated = 0x00000010U;
        __Vtask_aes128_expand_key__39__rcon = 1U;
        while (VL_GTS_III(32, 0x000000b0U, __Vtask_aes128_expand_key__39__generated)) {
            __Vtask_aes128_expand_key__39__temp[0U] 
                = __Vtask_aes128_expand_key__39__round_key.at(
                                                              (__Vtask_aes128_expand_key__39__generated 
                                                               - (IData)(4U)));
            __Vtask_aes128_expand_key__39__temp[1U] 
                = __Vtask_aes128_expand_key__39__round_key.at(
                                                              ((IData)(1U) 
                                                               + 
                                                               (__Vtask_aes128_expand_key__39__generated 
                                                                - (IData)(4U))));
            __Vtask_aes128_expand_key__39__temp[2U] 
                = __Vtask_aes128_expand_key__39__round_key.at(
                                                              ((IData)(2U) 
                                                               + 
                                                               (__Vtask_aes128_expand_key__39__generated 
                                                                - (IData)(4U))));
            __Vtask_aes128_expand_key__39__temp[3U] 
                = __Vtask_aes128_expand_key__39__round_key.at(
                                                              ((IData)(3U) 
                                                               + 
                                                               (__Vtask_aes128_expand_key__39__generated 
                                                                - (IData)(4U))));
            if ((0U == VL_MODDIVS_III(32, __Vtask_aes128_expand_key__39__generated, (IData)(0x00000010U)))) {
                __Vfunc_aes_sbox__40__a = __Vtask_aes128_expand_key__39__temp[1U];
                __Vfunc_aes_sbox__40__Vfuncout = 0U;
                __Vfunc_aes_sbox__40__Vfuncout = ((0x00000080U 
                                                   & (IData)(__Vfunc_aes_sbox__40__a))
                                                   ? 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__40__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__40__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x16U
                                                          : 0xbbU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x54U
                                                          : 0xb0U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x0fU
                                                          : 0x2dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x99U
                                                          : 0x41U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x68U
                                                          : 0x42U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xe6U
                                                          : 0xbfU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x0dU
                                                          : 0x89U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa1U
                                                          : 0x8cU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xdfU
                                                          : 0x28U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x55U
                                                          : 0xceU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xe9U
                                                          : 0x87U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x1eU
                                                          : 0x9bU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x94U
                                                          : 0x8eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd9U
                                                          : 0x69U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x11U
                                                          : 0x98U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xf8U
                                                          : 0xe1U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x9eU
                                                          : 0x1dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xc1U
                                                          : 0x86U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xb9U
                                                          : 0x57U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x35U
                                                          : 0x61U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x0eU
                                                          : 0xf6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 3U
                                                          : 0x48U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x66U
                                                          : 0xb5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x3eU
                                                          : 0x70U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x8aU
                                                          : 0x8bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xbdU
                                                          : 0x4bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x1fU
                                                          : 0x74U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xddU
                                                          : 0xe8U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xc6U
                                                          : 0xb4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa6U
                                                          : 0x1cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x2eU
                                                          : 0x25U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x78U
                                                          : 0xbaU))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__40__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 8U
                                                          : 0xaeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x7aU
                                                          : 0x65U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xeaU
                                                          : 0xf4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x56U
                                                          : 0x6cU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa9U
                                                          : 0x4eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd5U
                                                          : 0x8dU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x6dU
                                                          : 0x37U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xc8U
                                                          : 0xe7U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x79U
                                                          : 0xe4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x95U
                                                          : 0x91U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x62U
                                                          : 0xacU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd3U
                                                          : 0xc2U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x5cU
                                                          : 0x24U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 6U
                                                          : 0x49U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x0aU
                                                          : 0x3aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x32U
                                                          : 0xe0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xdbU
                                                          : 0x0bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x5eU
                                                          : 0xdeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x14U
                                                          : 0xb8U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xeeU
                                                          : 0x46U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x88U
                                                          : 0x90U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x2aU
                                                          : 0x22U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xdcU
                                                          : 0x4fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x81U
                                                          : 0x60U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x73U
                                                          : 0x19U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x5dU
                                                          : 0x64U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x3dU
                                                          : 0x7eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa7U
                                                          : 0xc4U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x17U
                                                          : 0x44U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x97U
                                                          : 0x5fU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xecU
                                                          : 0x13U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x0cU
                                                          : 0xcdU)))))))
                                                   : 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__40__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__40__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd2U
                                                          : 0xf3U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xffU
                                                          : 0x10U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x21U
                                                          : 0xdaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xb6U
                                                          : 0xbcU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xf5U
                                                          : 0x38U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x9dU
                                                          : 0x92U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x8fU
                                                          : 0x40U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa3U
                                                          : 0x51U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa8U
                                                          : 0x9fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x3cU
                                                          : 0x50U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x7fU
                                                          : 2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xf9U
                                                          : 0x45U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x85U
                                                          : 0x33U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x4dU
                                                          : 0x43U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xfbU
                                                          : 0xaaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xefU
                                                          : 0xd0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xcfU
                                                          : 0x58U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x4cU
                                                          : 0x4aU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x39U
                                                          : 0xbeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xcbU
                                                          : 0x6aU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x5bU
                                                          : 0xb1U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xfcU
                                                          : 0x20U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xedU
                                                          : 0U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd1U
                                                          : 0x53U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x84U
                                                          : 0x2fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xe3U
                                                          : 0x29U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xb3U
                                                          : 0xd6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x3bU
                                                          : 0x52U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa0U
                                                          : 0x5aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x6eU
                                                          : 0x1bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x1aU
                                                          : 0x2cU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x83U
                                                          : 9U))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__40__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x75U
                                                          : 0xb2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x27U
                                                          : 0xebU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xe2U
                                                          : 0x80U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x12U
                                                          : 7U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x9aU
                                                          : 5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x96U
                                                          : 0x18U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xc3U
                                                          : 0x23U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xc7U
                                                          : 4U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x15U
                                                          : 0x31U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd8U
                                                          : 0x71U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xf1U
                                                          : 0xe5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa5U
                                                          : 0x34U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xccU
                                                          : 0xf7U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x3fU
                                                          : 0x36U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x26U
                                                          : 0x93U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xfdU
                                                          : 0xb7U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__40__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xc0U
                                                          : 0x72U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xa4U
                                                          : 0x9cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xafU
                                                          : 0xa2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd4U
                                                          : 0xadU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xf0U
                                                          : 0x47U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x59U
                                                          : 0xfaU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x7dU
                                                          : 0xc9U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x82U
                                                          : 0xcaU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__40__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x76U
                                                          : 0xabU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xd7U
                                                          : 0xfeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x2bU
                                                          : 0x67U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 1U
                                                          : 0x30U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__40__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0xc5U
                                                          : 0x6fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x6bU
                                                          : 0xf2U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__40__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x7bU
                                                          : 0x77U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__40__a))
                                                          ? 0x7cU
                                                          : 0x63U))))))));
                __Vtask_aes128_expand_key__39____VlefCall_0__aes_sbox 
                    = __Vfunc_aes_sbox__40__Vfuncout;
                vlSymsp->TOP__mayo_crypto_pkg.__Vconcswap_1_hf8a3a0fa__0 
                    = ((IData)(__Vtask_aes128_expand_key__39____VlefCall_0__aes_sbox) 
                       ^ (IData)(__Vtask_aes128_expand_key__39__rcon));
                __Vfunc_aes_sbox__41__a = __Vtask_aes128_expand_key__39__temp[2U];
                __Vfunc_aes_sbox__41__Vfuncout = 0U;
                __Vfunc_aes_sbox__41__Vfuncout = ((0x00000080U 
                                                   & (IData)(__Vfunc_aes_sbox__41__a))
                                                   ? 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__41__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__41__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x16U
                                                          : 0xbbU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x54U
                                                          : 0xb0U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x0fU
                                                          : 0x2dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x99U
                                                          : 0x41U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x68U
                                                          : 0x42U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xe6U
                                                          : 0xbfU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x0dU
                                                          : 0x89U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa1U
                                                          : 0x8cU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xdfU
                                                          : 0x28U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x55U
                                                          : 0xceU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xe9U
                                                          : 0x87U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x1eU
                                                          : 0x9bU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x94U
                                                          : 0x8eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd9U
                                                          : 0x69U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x11U
                                                          : 0x98U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xf8U
                                                          : 0xe1U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x9eU
                                                          : 0x1dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xc1U
                                                          : 0x86U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xb9U
                                                          : 0x57U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x35U
                                                          : 0x61U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x0eU
                                                          : 0xf6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 3U
                                                          : 0x48U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x66U
                                                          : 0xb5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x3eU
                                                          : 0x70U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x8aU
                                                          : 0x8bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xbdU
                                                          : 0x4bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x1fU
                                                          : 0x74U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xddU
                                                          : 0xe8U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xc6U
                                                          : 0xb4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa6U
                                                          : 0x1cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x2eU
                                                          : 0x25U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x78U
                                                          : 0xbaU))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__41__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 8U
                                                          : 0xaeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x7aU
                                                          : 0x65U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xeaU
                                                          : 0xf4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x56U
                                                          : 0x6cU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa9U
                                                          : 0x4eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd5U
                                                          : 0x8dU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x6dU
                                                          : 0x37U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xc8U
                                                          : 0xe7U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x79U
                                                          : 0xe4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x95U
                                                          : 0x91U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x62U
                                                          : 0xacU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd3U
                                                          : 0xc2U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x5cU
                                                          : 0x24U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 6U
                                                          : 0x49U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x0aU
                                                          : 0x3aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x32U
                                                          : 0xe0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xdbU
                                                          : 0x0bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x5eU
                                                          : 0xdeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x14U
                                                          : 0xb8U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xeeU
                                                          : 0x46U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x88U
                                                          : 0x90U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x2aU
                                                          : 0x22U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xdcU
                                                          : 0x4fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x81U
                                                          : 0x60U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x73U
                                                          : 0x19U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x5dU
                                                          : 0x64U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x3dU
                                                          : 0x7eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa7U
                                                          : 0xc4U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x17U
                                                          : 0x44U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x97U
                                                          : 0x5fU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xecU
                                                          : 0x13U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x0cU
                                                          : 0xcdU)))))))
                                                   : 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__41__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__41__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd2U
                                                          : 0xf3U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xffU
                                                          : 0x10U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x21U
                                                          : 0xdaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xb6U
                                                          : 0xbcU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xf5U
                                                          : 0x38U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x9dU
                                                          : 0x92U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x8fU
                                                          : 0x40U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa3U
                                                          : 0x51U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa8U
                                                          : 0x9fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x3cU
                                                          : 0x50U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x7fU
                                                          : 2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xf9U
                                                          : 0x45U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x85U
                                                          : 0x33U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x4dU
                                                          : 0x43U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xfbU
                                                          : 0xaaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xefU
                                                          : 0xd0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xcfU
                                                          : 0x58U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x4cU
                                                          : 0x4aU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x39U
                                                          : 0xbeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xcbU
                                                          : 0x6aU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x5bU
                                                          : 0xb1U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xfcU
                                                          : 0x20U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xedU
                                                          : 0U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd1U
                                                          : 0x53U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x84U
                                                          : 0x2fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xe3U
                                                          : 0x29U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xb3U
                                                          : 0xd6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x3bU
                                                          : 0x52U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa0U
                                                          : 0x5aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x6eU
                                                          : 0x1bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x1aU
                                                          : 0x2cU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x83U
                                                          : 9U))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__41__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x75U
                                                          : 0xb2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x27U
                                                          : 0xebU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xe2U
                                                          : 0x80U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x12U
                                                          : 7U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x9aU
                                                          : 5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x96U
                                                          : 0x18U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xc3U
                                                          : 0x23U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xc7U
                                                          : 4U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x15U
                                                          : 0x31U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd8U
                                                          : 0x71U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xf1U
                                                          : 0xe5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa5U
                                                          : 0x34U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xccU
                                                          : 0xf7U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x3fU
                                                          : 0x36U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x26U
                                                          : 0x93U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xfdU
                                                          : 0xb7U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__41__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xc0U
                                                          : 0x72U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xa4U
                                                          : 0x9cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xafU
                                                          : 0xa2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd4U
                                                          : 0xadU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xf0U
                                                          : 0x47U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x59U
                                                          : 0xfaU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x7dU
                                                          : 0xc9U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x82U
                                                          : 0xcaU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__41__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x76U
                                                          : 0xabU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xd7U
                                                          : 0xfeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x2bU
                                                          : 0x67U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 1U
                                                          : 0x30U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__41__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0xc5U
                                                          : 0x6fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x6bU
                                                          : 0xf2U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__41__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x7bU
                                                          : 0x77U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__41__a))
                                                          ? 0x7cU
                                                          : 0x63U))))))));
                __Vtask_aes128_expand_key__39____VlefCall_1__aes_sbox 
                    = __Vfunc_aes_sbox__41__Vfuncout;
                __Vfunc_aes_sbox__42__a = __Vtask_aes128_expand_key__39__temp[3U];
                __Vfunc_aes_sbox__42__Vfuncout = 0U;
                __Vfunc_aes_sbox__42__Vfuncout = ((0x00000080U 
                                                   & (IData)(__Vfunc_aes_sbox__42__a))
                                                   ? 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__42__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__42__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x16U
                                                          : 0xbbU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x54U
                                                          : 0xb0U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x0fU
                                                          : 0x2dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x99U
                                                          : 0x41U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x68U
                                                          : 0x42U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xe6U
                                                          : 0xbfU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x0dU
                                                          : 0x89U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa1U
                                                          : 0x8cU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xdfU
                                                          : 0x28U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x55U
                                                          : 0xceU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xe9U
                                                          : 0x87U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x1eU
                                                          : 0x9bU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x94U
                                                          : 0x8eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd9U
                                                          : 0x69U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x11U
                                                          : 0x98U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xf8U
                                                          : 0xe1U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x9eU
                                                          : 0x1dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xc1U
                                                          : 0x86U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xb9U
                                                          : 0x57U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x35U
                                                          : 0x61U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x0eU
                                                          : 0xf6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 3U
                                                          : 0x48U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x66U
                                                          : 0xb5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x3eU
                                                          : 0x70U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x8aU
                                                          : 0x8bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xbdU
                                                          : 0x4bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x1fU
                                                          : 0x74U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xddU
                                                          : 0xe8U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xc6U
                                                          : 0xb4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa6U
                                                          : 0x1cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x2eU
                                                          : 0x25U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x78U
                                                          : 0xbaU))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__42__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 8U
                                                          : 0xaeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x7aU
                                                          : 0x65U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xeaU
                                                          : 0xf4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x56U
                                                          : 0x6cU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa9U
                                                          : 0x4eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd5U
                                                          : 0x8dU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x6dU
                                                          : 0x37U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xc8U
                                                          : 0xe7U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x79U
                                                          : 0xe4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x95U
                                                          : 0x91U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x62U
                                                          : 0xacU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd3U
                                                          : 0xc2U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x5cU
                                                          : 0x24U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 6U
                                                          : 0x49U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x0aU
                                                          : 0x3aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x32U
                                                          : 0xe0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xdbU
                                                          : 0x0bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x5eU
                                                          : 0xdeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x14U
                                                          : 0xb8U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xeeU
                                                          : 0x46U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x88U
                                                          : 0x90U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x2aU
                                                          : 0x22U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xdcU
                                                          : 0x4fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x81U
                                                          : 0x60U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x73U
                                                          : 0x19U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x5dU
                                                          : 0x64U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x3dU
                                                          : 0x7eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa7U
                                                          : 0xc4U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x17U
                                                          : 0x44U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x97U
                                                          : 0x5fU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xecU
                                                          : 0x13U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x0cU
                                                          : 0xcdU)))))))
                                                   : 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__42__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__42__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd2U
                                                          : 0xf3U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xffU
                                                          : 0x10U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x21U
                                                          : 0xdaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xb6U
                                                          : 0xbcU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xf5U
                                                          : 0x38U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x9dU
                                                          : 0x92U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x8fU
                                                          : 0x40U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa3U
                                                          : 0x51U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa8U
                                                          : 0x9fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x3cU
                                                          : 0x50U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x7fU
                                                          : 2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xf9U
                                                          : 0x45U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x85U
                                                          : 0x33U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x4dU
                                                          : 0x43U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xfbU
                                                          : 0xaaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xefU
                                                          : 0xd0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xcfU
                                                          : 0x58U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x4cU
                                                          : 0x4aU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x39U
                                                          : 0xbeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xcbU
                                                          : 0x6aU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x5bU
                                                          : 0xb1U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xfcU
                                                          : 0x20U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xedU
                                                          : 0U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd1U
                                                          : 0x53U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x84U
                                                          : 0x2fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xe3U
                                                          : 0x29U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xb3U
                                                          : 0xd6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x3bU
                                                          : 0x52U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa0U
                                                          : 0x5aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x6eU
                                                          : 0x1bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x1aU
                                                          : 0x2cU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x83U
                                                          : 9U))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__42__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x75U
                                                          : 0xb2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x27U
                                                          : 0xebU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xe2U
                                                          : 0x80U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x12U
                                                          : 7U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x9aU
                                                          : 5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x96U
                                                          : 0x18U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xc3U
                                                          : 0x23U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xc7U
                                                          : 4U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x15U
                                                          : 0x31U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd8U
                                                          : 0x71U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xf1U
                                                          : 0xe5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa5U
                                                          : 0x34U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xccU
                                                          : 0xf7U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x3fU
                                                          : 0x36U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x26U
                                                          : 0x93U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xfdU
                                                          : 0xb7U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__42__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xc0U
                                                          : 0x72U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xa4U
                                                          : 0x9cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xafU
                                                          : 0xa2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd4U
                                                          : 0xadU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xf0U
                                                          : 0x47U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x59U
                                                          : 0xfaU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x7dU
                                                          : 0xc9U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x82U
                                                          : 0xcaU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__42__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x76U
                                                          : 0xabU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xd7U
                                                          : 0xfeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x2bU
                                                          : 0x67U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 1U
                                                          : 0x30U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__42__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0xc5U
                                                          : 0x6fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x6bU
                                                          : 0xf2U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__42__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x7bU
                                                          : 0x77U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__42__a))
                                                          ? 0x7cU
                                                          : 0x63U))))))));
                __Vtask_aes128_expand_key__39____VlefCall_2__aes_sbox 
                    = __Vfunc_aes_sbox__42__Vfuncout;
                __Vfunc_aes_sbox__43__a = __Vtask_aes128_expand_key__39__temp[0U];
                __Vfunc_aes_sbox__43__Vfuncout = 0U;
                __Vfunc_aes_sbox__43__Vfuncout = ((0x00000080U 
                                                   & (IData)(__Vfunc_aes_sbox__43__a))
                                                   ? 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__43__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__43__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x16U
                                                          : 0xbbU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x54U
                                                          : 0xb0U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x0fU
                                                          : 0x2dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x99U
                                                          : 0x41U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x68U
                                                          : 0x42U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xe6U
                                                          : 0xbfU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x0dU
                                                          : 0x89U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa1U
                                                          : 0x8cU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xdfU
                                                          : 0x28U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x55U
                                                          : 0xceU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xe9U
                                                          : 0x87U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x1eU
                                                          : 0x9bU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x94U
                                                          : 0x8eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd9U
                                                          : 0x69U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x11U
                                                          : 0x98U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xf8U
                                                          : 0xe1U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x9eU
                                                          : 0x1dU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xc1U
                                                          : 0x86U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xb9U
                                                          : 0x57U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x35U
                                                          : 0x61U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x0eU
                                                          : 0xf6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 3U
                                                          : 0x48U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x66U
                                                          : 0xb5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x3eU
                                                          : 0x70U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x8aU
                                                          : 0x8bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xbdU
                                                          : 0x4bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x1fU
                                                          : 0x74U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xddU
                                                          : 0xe8U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xc6U
                                                          : 0xb4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa6U
                                                          : 0x1cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x2eU
                                                          : 0x25U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x78U
                                                          : 0xbaU))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__43__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 8U
                                                          : 0xaeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x7aU
                                                          : 0x65U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xeaU
                                                          : 0xf4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x56U
                                                          : 0x6cU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa9U
                                                          : 0x4eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd5U
                                                          : 0x8dU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x6dU
                                                          : 0x37U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xc8U
                                                          : 0xe7U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x79U
                                                          : 0xe4U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x95U
                                                          : 0x91U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x62U
                                                          : 0xacU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd3U
                                                          : 0xc2U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x5cU
                                                          : 0x24U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 6U
                                                          : 0x49U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x0aU
                                                          : 0x3aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x32U
                                                          : 0xe0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xdbU
                                                          : 0x0bU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x5eU
                                                          : 0xdeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x14U
                                                          : 0xb8U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xeeU
                                                          : 0x46U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x88U
                                                          : 0x90U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x2aU
                                                          : 0x22U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xdcU
                                                          : 0x4fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x81U
                                                          : 0x60U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x73U
                                                          : 0x19U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x5dU
                                                          : 0x64U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x3dU
                                                          : 0x7eU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa7U
                                                          : 0xc4U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x17U
                                                          : 0x44U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x97U
                                                          : 0x5fU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xecU
                                                          : 0x13U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x0cU
                                                          : 0xcdU)))))))
                                                   : 
                                                  ((0x00000040U 
                                                    & (IData)(__Vfunc_aes_sbox__43__a))
                                                    ? 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__43__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd2U
                                                          : 0xf3U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xffU
                                                          : 0x10U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x21U
                                                          : 0xdaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xb6U
                                                          : 0xbcU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xf5U
                                                          : 0x38U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x9dU
                                                          : 0x92U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x8fU
                                                          : 0x40U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa3U
                                                          : 0x51U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa8U
                                                          : 0x9fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x3cU
                                                          : 0x50U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x7fU
                                                          : 2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xf9U
                                                          : 0x45U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x85U
                                                          : 0x33U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x4dU
                                                          : 0x43U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xfbU
                                                          : 0xaaU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xefU
                                                          : 0xd0U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xcfU
                                                          : 0x58U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x4cU
                                                          : 0x4aU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x39U
                                                          : 0xbeU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xcbU
                                                          : 0x6aU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x5bU
                                                          : 0xb1U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xfcU
                                                          : 0x20U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xedU
                                                          : 0U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd1U
                                                          : 0x53U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x84U
                                                          : 0x2fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xe3U
                                                          : 0x29U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xb3U
                                                          : 0xd6U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x3bU
                                                          : 0x52U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa0U
                                                          : 0x5aU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x6eU
                                                          : 0x1bU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x1aU
                                                          : 0x2cU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x83U
                                                          : 9U))))))
                                                    : 
                                                   ((0x00000020U 
                                                     & (IData)(__Vfunc_aes_sbox__43__a))
                                                     ? 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x75U
                                                          : 0xb2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x27U
                                                          : 0xebU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xe2U
                                                          : 0x80U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x12U
                                                          : 7U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x9aU
                                                          : 5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x96U
                                                          : 0x18U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xc3U
                                                          : 0x23U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xc7U
                                                          : 4U))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x15U
                                                          : 0x31U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd8U
                                                          : 0x71U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xf1U
                                                          : 0xe5U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa5U
                                                          : 0x34U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xccU
                                                          : 0xf7U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x3fU
                                                          : 0x36U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x26U
                                                          : 0x93U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xfdU
                                                          : 0xb7U)))))
                                                     : 
                                                    ((0x00000010U 
                                                      & (IData)(__Vfunc_aes_sbox__43__a))
                                                      ? 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xc0U
                                                          : 0x72U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xa4U
                                                          : 0x9cU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xafU
                                                          : 0xa2U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd4U
                                                          : 0xadU)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xf0U
                                                          : 0x47U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x59U
                                                          : 0xfaU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x7dU
                                                          : 0xc9U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x82U
                                                          : 0xcaU))))
                                                      : 
                                                     ((8U 
                                                       & (IData)(__Vfunc_aes_sbox__43__a))
                                                       ? 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x76U
                                                          : 0xabU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xd7U
                                                          : 0xfeU))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x2bU
                                                          : 0x67U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 1U
                                                          : 0x30U)))
                                                       : 
                                                      ((4U 
                                                        & (IData)(__Vfunc_aes_sbox__43__a))
                                                        ? 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0xc5U
                                                          : 0x6fU)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x6bU
                                                          : 0xf2U))
                                                        : 
                                                       ((2U 
                                                         & (IData)(__Vfunc_aes_sbox__43__a))
                                                         ? 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x7bU
                                                          : 0x77U)
                                                         : 
                                                        ((1U 
                                                          & (IData)(__Vfunc_aes_sbox__43__a))
                                                          ? 0x7cU
                                                          : 0x63U))))))));
                __Vtask_aes128_expand_key__39____VlefCall_3__aes_sbox 
                    = __Vfunc_aes_sbox__43__Vfuncout;
                vlSymsp->TOP__mayo_crypto_pkg.__Vconcswap_1_h2cad3e86__0 
                    = (((IData)(__Vtask_aes128_expand_key__39____VlefCall_1__aes_sbox) 
                        << 0x00000010U) | (((IData)(__Vtask_aes128_expand_key__39____VlefCall_2__aes_sbox) 
                                            << 8U) 
                                           | (IData)(__Vtask_aes128_expand_key__39____VlefCall_3__aes_sbox)));
                __Vtask_aes128_expand_key__39__temp[0U] 
                    = vlSymsp->TOP__mayo_crypto_pkg.__Vconcswap_1_hf8a3a0fa__0;
                __Vtask_aes128_expand_key__39__temp[1U] 
                    = (0x000000ffU & (vlSymsp->TOP__mayo_crypto_pkg.__Vconcswap_1_h2cad3e86__0 
                                      >> 0x00000010U));
                __Vtask_aes128_expand_key__39__temp[2U] 
                    = (0x000000ffU & (vlSymsp->TOP__mayo_crypto_pkg.__Vconcswap_1_h2cad3e86__0 
                                      >> 8U));
                __Vtask_aes128_expand_key__39__temp[3U] 
                    = (0x000000ffU & vlSymsp->TOP__mayo_crypto_pkg.__Vconcswap_1_h2cad3e86__0);
                __Vfunc_xtime8__44__x = __Vtask_aes128_expand_key__39__rcon;
                __Vfunc_xtime8__44__Vfuncout = 0U;
                __Vfunc_xtime8__44__Vfuncout = (0x000000ffU 
                                                & (((IData)(__Vfunc_xtime8__44__x) 
                                                    << 1U) 
                                                   ^ 
                                                   ((0x00000080U 
                                                     & (IData)(__Vfunc_xtime8__44__x))
                                                     ? 0x1bU
                                                     : 0U)));
                __Vtask_aes128_expand_key__39__rcon 
                    = __Vfunc_xtime8__44__Vfuncout;
            }
            __Vtask_aes128_expand_key__39__round_key.atWrite(__Vtask_aes128_expand_key__39__generated) 
                = (__Vtask_aes128_expand_key__39__round_key.at(
                                                               (__Vtask_aes128_expand_key__39__generated 
                                                                - (IData)(0x00000010U))) 
                   ^ __Vtask_aes128_expand_key__39__temp[0U]);
            __Vtask_aes128_expand_key__39__generated 
                = ((IData)(1U) + __Vtask_aes128_expand_key__39__generated);
            __Vtask_aes128_expand_key__39__round_key.atWrite(__Vtask_aes128_expand_key__39__generated) 
                = (__Vtask_aes128_expand_key__39__round_key.at(
                                                               (__Vtask_aes128_expand_key__39__generated 
                                                                - (IData)(0x00000010U))) 
                   ^ __Vtask_aes128_expand_key__39__temp[1U]);
            __Vtask_aes128_expand_key__39__generated 
                = ((IData)(1U) + __Vtask_aes128_expand_key__39__generated);
            __Vtask_aes128_expand_key__39__round_key.atWrite(__Vtask_aes128_expand_key__39__generated) 
                = (__Vtask_aes128_expand_key__39__round_key.at(
                                                               (__Vtask_aes128_expand_key__39__generated 
                                                                - (IData)(0x00000010U))) 
                   ^ __Vtask_aes128_expand_key__39__temp[2U]);
            __Vtask_aes128_expand_key__39__generated 
                = ((IData)(1U) + __Vtask_aes128_expand_key__39__generated);
            __Vtask_aes128_expand_key__39__round_key.atWrite(__Vtask_aes128_expand_key__39__generated) 
                = (__Vtask_aes128_expand_key__39__round_key.at(
                                                               (__Vtask_aes128_expand_key__39__generated 
                                                                - (IData)(0x00000010U))) 
                   ^ __Vtask_aes128_expand_key__39__temp[3U]);
            __Vtask_aes128_expand_key__39__generated 
                = ((IData)(1U) + __Vtask_aes128_expand_key__39__generated);
        }
        __Vtask_aes128_ctr__38__round_key = __Vtask_aes128_expand_key__39__round_key;
        __Vtask_aes128_ctr__38__stream.renew(__Vtask_aes128_ctr__38__out_len);
        __Vtask_aes128_ctr__38__pos = 0U;
        __Vtask_aes128_ctr__38__value = 0U;
        while (VL_LTS_III(32, __Vtask_aes128_ctr__38__pos, __Vtask_aes128_ctr__38__out_len)) {
            __Vfunc_aes128_encrypt_counter__45__round_key 
                = __Vtask_aes128_ctr__38__round_key;
            __Vfunc_aes128_encrypt_counter__45__value 
                = __Vtask_aes128_ctr__38__value;
            VL_ZERO_W(128, __Vfunc_aes128_encrypt_counter__45__Vfuncout);
            for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
                __Vfunc_aes128_encrypt_counter__45__s[__Vi0] = 0;
            }
            for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
                __Vfunc_aes128_encrypt_counter__45__t[__Vi0] = 0;
            }
            __Vfunc_aes128_encrypt_counter__45__a0 = 0U;
            __Vfunc_aes128_encrypt_counter__45__a1 = 0U;
            __Vfunc_aes128_encrypt_counter__45__a2 = 0U;
            __Vfunc_aes128_encrypt_counter__45__a3 = 0U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            VL_ZERO_W(128, __Vfunc_aes128_encrypt_counter__45__result);
            __Vfunc_aes128_encrypt_counter__45__i = 0U;
            __Vfunc_aes128_encrypt_counter__45__r = 0U;
            __Vfunc_aes128_encrypt_counter__45__i = 0U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[0U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(0U);
            __Vfunc_aes128_encrypt_counter__45__i = 1U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[1U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(1U);
            __Vfunc_aes128_encrypt_counter__45__i = 2U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[2U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(2U);
            __Vfunc_aes128_encrypt_counter__45__i = 3U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[3U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(3U);
            __Vfunc_aes128_encrypt_counter__45__i = 4U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[4U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(4U);
            __Vfunc_aes128_encrypt_counter__45__i = 5U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[5U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(5U);
            __Vfunc_aes128_encrypt_counter__45__i = 6U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[6U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(6U);
            __Vfunc_aes128_encrypt_counter__45__i = 7U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[7U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(7U);
            __Vfunc_aes128_encrypt_counter__45__i = 8U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[8U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(8U);
            __Vfunc_aes128_encrypt_counter__45__i = 9U;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[9U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(9U);
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000aU;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[10U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(0x0000000aU);
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000bU;
            __Vfunc_aes128_encrypt_counter__45__plain = 0U;
            __Vfunc_aes128_encrypt_counter__45__s[11U] 
                = __Vfunc_aes128_encrypt_counter__45__round_key.at(0x0000000bU);
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000cU;
            __Vfunc_aes128_encrypt_counter__45__plain 
                = (__Vfunc_aes128_encrypt_counter__45__value 
                   >> 0x00000018U);
            __Vfunc_aes128_encrypt_counter__45__s[12U] 
                = ((IData)(__Vfunc_aes128_encrypt_counter__45__plain) 
                   ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(0x0000000cU));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000dU;
            __Vfunc_aes128_encrypt_counter__45__plain 
                = (0x000000ffU & (__Vfunc_aes128_encrypt_counter__45__value 
                                  >> 0x00000010U));
            __Vfunc_aes128_encrypt_counter__45__s[13U] 
                = ((IData)(__Vfunc_aes128_encrypt_counter__45__plain) 
                   ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(0x0000000dU));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000eU;
            __Vfunc_aes128_encrypt_counter__45__plain 
                = (0x000000ffU & (__Vfunc_aes128_encrypt_counter__45__value 
                                  >> 8U));
            __Vfunc_aes128_encrypt_counter__45__s[14U] 
                = ((IData)(__Vfunc_aes128_encrypt_counter__45__plain) 
                   ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(0x0000000eU));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000fU;
            __Vfunc_aes128_encrypt_counter__45__plain 
                = (0x000000ffU & __Vfunc_aes128_encrypt_counter__45__value);
            __Vfunc_aes128_encrypt_counter__45__s[15U] 
                = ((IData)(__Vfunc_aes128_encrypt_counter__45__plain) 
                   ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(0x0000000fU));
            __Vfunc_aes128_encrypt_counter__45__i = 0x00000010U;
            __Vfunc_aes128_encrypt_counter__45__r = 1U;
            while (VL_GTES_III(32, 0x0000000aU, __Vfunc_aes128_encrypt_counter__45__r)) {
                __Vfunc_aes128_encrypt_counter__45__i = 0U;
                while (VL_GTS_III(32, 0x00000010U, __Vfunc_aes128_encrypt_counter__45__i)) {
                    __Vfunc_aes_sbox__46__a = __Vfunc_aes128_encrypt_counter__45__s
                        [(0x0000000fU & __Vfunc_aes128_encrypt_counter__45__i)];
                    __Vfunc_aes_sbox__46__Vfuncout = 0U;
                    __Vfunc_aes_sbox__46__Vfuncout 
                        = ((0x00000080U & (IData)(__Vfunc_aes_sbox__46__a))
                            ? ((0x00000040U & (IData)(__Vfunc_aes_sbox__46__a))
                                ? ((0x00000020U & (IData)(__Vfunc_aes_sbox__46__a))
                                    ? ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x16U
                                                     : 0xbbU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x54U
                                                     : 0xb0U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x0fU
                                                     : 0x2dU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x99U
                                                     : 0x41U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x68U
                                                     : 0x42U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xe6U
                                                     : 0xbfU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x0dU
                                                     : 0x89U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa1U
                                                     : 0x8cU))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xdfU
                                                     : 0x28U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x55U
                                                     : 0xceU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xe9U
                                                     : 0x87U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x1eU
                                                     : 0x9bU)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x94U
                                                     : 0x8eU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd9U
                                                     : 0x69U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x11U
                                                     : 0x98U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xf8U
                                                     : 0xe1U)))))
                                    : ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x9eU
                                                     : 0x1dU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xc1U
                                                     : 0x86U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xb9U
                                                     : 0x57U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x35U
                                                     : 0x61U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x0eU
                                                     : 0xf6U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 3U
                                                     : 0x48U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x66U
                                                     : 0xb5U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x3eU
                                                     : 0x70U))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x8aU
                                                     : 0x8bU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xbdU
                                                     : 0x4bU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x1fU
                                                     : 0x74U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xddU
                                                     : 0xe8U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xc6U
                                                     : 0xb4U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa6U
                                                     : 0x1cU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x2eU
                                                     : 0x25U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x78U
                                                     : 0xbaU))))))
                                : ((0x00000020U & (IData)(__Vfunc_aes_sbox__46__a))
                                    ? ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 8U
                                                     : 0xaeU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x7aU
                                                     : 0x65U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xeaU
                                                     : 0xf4U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x56U
                                                     : 0x6cU)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa9U
                                                     : 0x4eU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd5U
                                                     : 0x8dU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x6dU
                                                     : 0x37U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xc8U
                                                     : 0xe7U))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x79U
                                                     : 0xe4U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x95U
                                                     : 0x91U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x62U
                                                     : 0xacU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd3U
                                                     : 0xc2U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x5cU
                                                     : 0x24U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 6U
                                                     : 0x49U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x0aU
                                                     : 0x3aU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x32U
                                                     : 0xe0U)))))
                                    : ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xdbU
                                                     : 0x0bU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x5eU
                                                     : 0xdeU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x14U
                                                     : 0xb8U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xeeU
                                                     : 0x46U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x88U
                                                     : 0x90U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x2aU
                                                     : 0x22U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xdcU
                                                     : 0x4fU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x81U
                                                     : 0x60U))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x73U
                                                     : 0x19U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x5dU
                                                     : 0x64U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x3dU
                                                     : 0x7eU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa7U
                                                     : 0xc4U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x17U
                                                     : 0x44U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x97U
                                                     : 0x5fU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xecU
                                                     : 0x13U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x0cU
                                                     : 0xcdU)))))))
                            : ((0x00000040U & (IData)(__Vfunc_aes_sbox__46__a))
                                ? ((0x00000020U & (IData)(__Vfunc_aes_sbox__46__a))
                                    ? ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd2U
                                                     : 0xf3U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xffU
                                                     : 0x10U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x21U
                                                     : 0xdaU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xb6U
                                                     : 0xbcU)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xf5U
                                                     : 0x38U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x9dU
                                                     : 0x92U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x8fU
                                                     : 0x40U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa3U
                                                     : 0x51U))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa8U
                                                     : 0x9fU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x3cU
                                                     : 0x50U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x7fU
                                                     : 2U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xf9U
                                                     : 0x45U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x85U
                                                     : 0x33U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x4dU
                                                     : 0x43U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xfbU
                                                     : 0xaaU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xefU
                                                     : 0xd0U)))))
                                    : ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xcfU
                                                     : 0x58U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x4cU
                                                     : 0x4aU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x39U
                                                     : 0xbeU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xcbU
                                                     : 0x6aU)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x5bU
                                                     : 0xb1U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xfcU
                                                     : 0x20U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xedU
                                                     : 0U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd1U
                                                     : 0x53U))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x84U
                                                     : 0x2fU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xe3U
                                                     : 0x29U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xb3U
                                                     : 0xd6U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x3bU
                                                     : 0x52U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa0U
                                                     : 0x5aU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x6eU
                                                     : 0x1bU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x1aU
                                                     : 0x2cU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x83U
                                                     : 9U))))))
                                : ((0x00000020U & (IData)(__Vfunc_aes_sbox__46__a))
                                    ? ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x75U
                                                     : 0xb2U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x27U
                                                     : 0xebU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xe2U
                                                     : 0x80U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x12U
                                                     : 7U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x9aU
                                                     : 5U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x96U
                                                     : 0x18U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xc3U
                                                     : 0x23U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xc7U
                                                     : 4U))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x15U
                                                     : 0x31U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd8U
                                                     : 0x71U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xf1U
                                                     : 0xe5U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa5U
                                                     : 0x34U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xccU
                                                     : 0xf7U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x3fU
                                                     : 0x36U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x26U
                                                     : 0x93U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xfdU
                                                     : 0xb7U)))))
                                    : ((0x00000010U 
                                        & (IData)(__Vfunc_aes_sbox__46__a))
                                        ? ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xc0U
                                                     : 0x72U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xa4U
                                                     : 0x9cU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xafU
                                                     : 0xa2U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd4U
                                                     : 0xadU)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xf0U
                                                     : 0x47U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x59U
                                                     : 0xfaU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x7dU
                                                     : 0xc9U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x82U
                                                     : 0xcaU))))
                                        : ((8U & (IData)(__Vfunc_aes_sbox__46__a))
                                            ? ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x76U
                                                     : 0xabU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xd7U
                                                     : 0xfeU))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x2bU
                                                     : 0x67U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 1U
                                                     : 0x30U)))
                                            : ((4U 
                                                & (IData)(__Vfunc_aes_sbox__46__a))
                                                ? (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0xc5U
                                                     : 0x6fU)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x6bU
                                                     : 0xf2U))
                                                : (
                                                   (2U 
                                                    & (IData)(__Vfunc_aes_sbox__46__a))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x7bU
                                                     : 0x77U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_aes_sbox__46__a))
                                                     ? 0x7cU
                                                     : 0x63U))))))));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_0__aes_sbox 
                        = __Vfunc_aes_sbox__46__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[(0x0000000fU 
                                                           & __Vfunc_aes128_encrypt_counter__45__i)] 
                        = __Vfunc_aes128_encrypt_counter__45____VlefCall_0__aes_sbox;
                    __Vfunc_aes128_encrypt_counter__45__i 
                        = ((IData)(1U) + __Vfunc_aes128_encrypt_counter__45__i);
                }
                __Vfunc_aes128_encrypt_counter__45__s[0U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[0U];
                __Vfunc_aes128_encrypt_counter__45__s[1U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[5U];
                __Vfunc_aes128_encrypt_counter__45__s[2U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[10U];
                __Vfunc_aes128_encrypt_counter__45__s[3U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[15U];
                __Vfunc_aes128_encrypt_counter__45__s[4U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[4U];
                __Vfunc_aes128_encrypt_counter__45__s[5U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[9U];
                __Vfunc_aes128_encrypt_counter__45__s[6U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[14U];
                __Vfunc_aes128_encrypt_counter__45__s[7U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[3U];
                __Vfunc_aes128_encrypt_counter__45__s[8U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[8U];
                __Vfunc_aes128_encrypt_counter__45__s[9U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[13U];
                __Vfunc_aes128_encrypt_counter__45__s[10U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[2U];
                __Vfunc_aes128_encrypt_counter__45__s[11U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[7U];
                __Vfunc_aes128_encrypt_counter__45__s[12U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[12U];
                __Vfunc_aes128_encrypt_counter__45__s[13U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[1U];
                __Vfunc_aes128_encrypt_counter__45__s[14U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[6U];
                __Vfunc_aes128_encrypt_counter__45__s[15U] 
                    = __Vfunc_aes128_encrypt_counter__45__t[11U];
                if (VL_GTS_III(32, 0x0000000aU, __Vfunc_aes128_encrypt_counter__45__r)) {
                    __Vfunc_aes128_encrypt_counter__45__a0 
                        = __Vfunc_aes128_encrypt_counter__45__s[0U];
                    __Vfunc_aes128_encrypt_counter__45__a1 
                        = __Vfunc_aes128_encrypt_counter__45__s[1U];
                    __Vfunc_aes128_encrypt_counter__45__a2 
                        = __Vfunc_aes128_encrypt_counter__45__s[2U];
                    __Vfunc_aes128_encrypt_counter__45__a3 
                        = __Vfunc_aes128_encrypt_counter__45__s[3U];
                    __Vfunc_xtime8__47__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__47__Vfuncout = 0U;
                    __Vfunc_xtime8__47__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__47__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__47__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8 
                        = __Vfunc_xtime8__47__Vfuncout;
                    __Vfunc_xtime8__48__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__48__Vfuncout = 0U;
                    __Vfunc_xtime8__48__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__48__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__48__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8 
                        = __Vfunc_xtime8__48__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[0U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8) 
                             ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8) 
                                ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1))) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__49__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__49__Vfuncout = 0U;
                    __Vfunc_xtime8__49__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__49__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__49__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8 
                        = __Vfunc_xtime8__49__Vfuncout;
                    __Vfunc_xtime8__50__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__50__Vfuncout = 0U;
                    __Vfunc_xtime8__50__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__50__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__50__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8 
                        = __Vfunc_xtime8__50__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[1U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8)) 
                            ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8) 
                               ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2))) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__51__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__51__Vfuncout = 0U;
                    __Vfunc_xtime8__51__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__51__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__51__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8 
                        = __Vfunc_xtime8__51__Vfuncout;
                    __Vfunc_xtime8__52__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__52__Vfuncout = 0U;
                    __Vfunc_xtime8__52__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__52__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__52__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8 
                        = __Vfunc_xtime8__52__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[2U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8)) 
                           ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3)));
                    __Vfunc_xtime8__53__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__53__Vfuncout = 0U;
                    __Vfunc_xtime8__53__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__53__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__53__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8 
                        = __Vfunc_xtime8__53__Vfuncout;
                    __Vfunc_xtime8__54__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__54__Vfuncout = 0U;
                    __Vfunc_xtime8__54__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__54__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__54__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8 
                        = __Vfunc_xtime8__54__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[3U] 
                        = (((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a0)) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8));
                    __Vfunc_aes128_encrypt_counter__45__s[0U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[0U];
                    __Vfunc_aes128_encrypt_counter__45__s[1U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[1U];
                    __Vfunc_aes128_encrypt_counter__45__s[2U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[2U];
                    __Vfunc_aes128_encrypt_counter__45__s[3U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[3U];
                    __Vfunc_aes128_encrypt_counter__45__a0 
                        = __Vfunc_aes128_encrypt_counter__45__s[4U];
                    __Vfunc_aes128_encrypt_counter__45__a1 
                        = __Vfunc_aes128_encrypt_counter__45__s[5U];
                    __Vfunc_aes128_encrypt_counter__45__a2 
                        = __Vfunc_aes128_encrypt_counter__45__s[6U];
                    __Vfunc_aes128_encrypt_counter__45__a3 
                        = __Vfunc_aes128_encrypt_counter__45__s[7U];
                    __Vfunc_xtime8__47__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__47__Vfuncout = 0U;
                    __Vfunc_xtime8__47__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__47__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__47__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8 
                        = __Vfunc_xtime8__47__Vfuncout;
                    __Vfunc_xtime8__48__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__48__Vfuncout = 0U;
                    __Vfunc_xtime8__48__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__48__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__48__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8 
                        = __Vfunc_xtime8__48__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[4U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8) 
                             ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8) 
                                ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1))) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__49__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__49__Vfuncout = 0U;
                    __Vfunc_xtime8__49__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__49__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__49__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8 
                        = __Vfunc_xtime8__49__Vfuncout;
                    __Vfunc_xtime8__50__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__50__Vfuncout = 0U;
                    __Vfunc_xtime8__50__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__50__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__50__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8 
                        = __Vfunc_xtime8__50__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[5U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8)) 
                            ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8) 
                               ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2))) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__51__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__51__Vfuncout = 0U;
                    __Vfunc_xtime8__51__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__51__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__51__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8 
                        = __Vfunc_xtime8__51__Vfuncout;
                    __Vfunc_xtime8__52__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__52__Vfuncout = 0U;
                    __Vfunc_xtime8__52__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__52__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__52__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8 
                        = __Vfunc_xtime8__52__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[6U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8)) 
                           ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3)));
                    __Vfunc_xtime8__53__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__53__Vfuncout = 0U;
                    __Vfunc_xtime8__53__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__53__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__53__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8 
                        = __Vfunc_xtime8__53__Vfuncout;
                    __Vfunc_xtime8__54__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__54__Vfuncout = 0U;
                    __Vfunc_xtime8__54__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__54__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__54__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8 
                        = __Vfunc_xtime8__54__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[7U] 
                        = (((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a0)) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8));
                    __Vfunc_aes128_encrypt_counter__45__s[4U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[4U];
                    __Vfunc_aes128_encrypt_counter__45__s[5U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[5U];
                    __Vfunc_aes128_encrypt_counter__45__s[6U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[6U];
                    __Vfunc_aes128_encrypt_counter__45__s[7U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[7U];
                    __Vfunc_aes128_encrypt_counter__45__a0 
                        = __Vfunc_aes128_encrypt_counter__45__s[8U];
                    __Vfunc_aes128_encrypt_counter__45__a1 
                        = __Vfunc_aes128_encrypt_counter__45__s[9U];
                    __Vfunc_aes128_encrypt_counter__45__a2 
                        = __Vfunc_aes128_encrypt_counter__45__s[10U];
                    __Vfunc_aes128_encrypt_counter__45__a3 
                        = __Vfunc_aes128_encrypt_counter__45__s[11U];
                    __Vfunc_xtime8__47__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__47__Vfuncout = 0U;
                    __Vfunc_xtime8__47__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__47__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__47__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8 
                        = __Vfunc_xtime8__47__Vfuncout;
                    __Vfunc_xtime8__48__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__48__Vfuncout = 0U;
                    __Vfunc_xtime8__48__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__48__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__48__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8 
                        = __Vfunc_xtime8__48__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[8U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8) 
                             ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8) 
                                ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1))) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__49__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__49__Vfuncout = 0U;
                    __Vfunc_xtime8__49__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__49__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__49__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8 
                        = __Vfunc_xtime8__49__Vfuncout;
                    __Vfunc_xtime8__50__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__50__Vfuncout = 0U;
                    __Vfunc_xtime8__50__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__50__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__50__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8 
                        = __Vfunc_xtime8__50__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[9U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8)) 
                            ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8) 
                               ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2))) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__51__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__51__Vfuncout = 0U;
                    __Vfunc_xtime8__51__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__51__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__51__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8 
                        = __Vfunc_xtime8__51__Vfuncout;
                    __Vfunc_xtime8__52__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__52__Vfuncout = 0U;
                    __Vfunc_xtime8__52__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__52__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__52__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8 
                        = __Vfunc_xtime8__52__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[10U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8)) 
                           ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3)));
                    __Vfunc_xtime8__53__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__53__Vfuncout = 0U;
                    __Vfunc_xtime8__53__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__53__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__53__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8 
                        = __Vfunc_xtime8__53__Vfuncout;
                    __Vfunc_xtime8__54__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__54__Vfuncout = 0U;
                    __Vfunc_xtime8__54__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__54__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__54__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8 
                        = __Vfunc_xtime8__54__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[11U] 
                        = (((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a0)) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8));
                    __Vfunc_aes128_encrypt_counter__45__s[8U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[8U];
                    __Vfunc_aes128_encrypt_counter__45__s[9U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[9U];
                    __Vfunc_aes128_encrypt_counter__45__s[10U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[10U];
                    __Vfunc_aes128_encrypt_counter__45__s[11U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[11U];
                    __Vfunc_aes128_encrypt_counter__45__a0 
                        = __Vfunc_aes128_encrypt_counter__45__s[12U];
                    __Vfunc_aes128_encrypt_counter__45__a1 
                        = __Vfunc_aes128_encrypt_counter__45__s[13U];
                    __Vfunc_aes128_encrypt_counter__45__a2 
                        = __Vfunc_aes128_encrypt_counter__45__s[14U];
                    __Vfunc_aes128_encrypt_counter__45__a3 
                        = __Vfunc_aes128_encrypt_counter__45__s[15U];
                    __Vfunc_xtime8__47__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__47__Vfuncout = 0U;
                    __Vfunc_xtime8__47__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__47__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__47__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8 
                        = __Vfunc_xtime8__47__Vfuncout;
                    __Vfunc_xtime8__48__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__48__Vfuncout = 0U;
                    __Vfunc_xtime8__48__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__48__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__48__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8 
                        = __Vfunc_xtime8__48__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[12U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_1__xtime8) 
                             ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_2__xtime8) 
                                ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1))) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__49__x = __Vfunc_aes128_encrypt_counter__45__a1;
                    __Vfunc_xtime8__49__Vfuncout = 0U;
                    __Vfunc_xtime8__49__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__49__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__49__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8 
                        = __Vfunc_xtime8__49__Vfuncout;
                    __Vfunc_xtime8__50__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__50__Vfuncout = 0U;
                    __Vfunc_xtime8__50__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__50__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__50__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8 
                        = __Vfunc_xtime8__50__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[13U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_3__xtime8)) 
                            ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_4__xtime8) 
                               ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2))) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3));
                    __Vfunc_xtime8__51__x = __Vfunc_aes128_encrypt_counter__45__a2;
                    __Vfunc_xtime8__51__Vfuncout = 0U;
                    __Vfunc_xtime8__51__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__51__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__51__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8 
                        = __Vfunc_xtime8__51__Vfuncout;
                    __Vfunc_xtime8__52__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__52__Vfuncout = 0U;
                    __Vfunc_xtime8__52__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__52__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__52__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8 
                        = __Vfunc_xtime8__52__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[14U] 
                        = ((((IData)(__Vfunc_aes128_encrypt_counter__45__a0) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_5__xtime8)) 
                           ^ ((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_6__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a3)));
                    __Vfunc_xtime8__53__x = __Vfunc_aes128_encrypt_counter__45__a0;
                    __Vfunc_xtime8__53__Vfuncout = 0U;
                    __Vfunc_xtime8__53__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__53__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__53__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8 
                        = __Vfunc_xtime8__53__Vfuncout;
                    __Vfunc_xtime8__54__x = __Vfunc_aes128_encrypt_counter__45__a3;
                    __Vfunc_xtime8__54__Vfuncout = 0U;
                    __Vfunc_xtime8__54__Vfuncout = 
                        (0x000000ffU & (((IData)(__Vfunc_xtime8__54__x) 
                                         << 1U) ^ (
                                                   (0x00000080U 
                                                    & (IData)(__Vfunc_xtime8__54__x))
                                                    ? 0x1bU
                                                    : 0U)));
                    __Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8 
                        = __Vfunc_xtime8__54__Vfuncout;
                    __Vfunc_aes128_encrypt_counter__45__t[15U] 
                        = (((((IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_7__xtime8) 
                              ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a0)) 
                             ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a1)) 
                            ^ (IData)(__Vfunc_aes128_encrypt_counter__45__a2)) 
                           ^ (IData)(__Vfunc_aes128_encrypt_counter__45____VlefCall_8__xtime8));
                    __Vfunc_aes128_encrypt_counter__45__s[12U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[12U];
                    __Vfunc_aes128_encrypt_counter__45__s[13U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[13U];
                    __Vfunc_aes128_encrypt_counter__45__s[14U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[14U];
                    __Vfunc_aes128_encrypt_counter__45__s[15U] 
                        = __Vfunc_aes128_encrypt_counter__45__t[15U];
                }
                __Vfunc_aes128_encrypt_counter__45__i = 0U;
                __Vfunc_aes128_encrypt_counter__45__s[0U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[0U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          (__Vfunc_aes128_encrypt_counter__45__r 
                                                                           << 4U)));
                __Vfunc_aes128_encrypt_counter__45__i = 1U;
                __Vfunc_aes128_encrypt_counter__45__s[1U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[1U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(1U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 2U;
                __Vfunc_aes128_encrypt_counter__45__s[2U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[2U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(2U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 3U;
                __Vfunc_aes128_encrypt_counter__45__s[3U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[3U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(3U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 4U;
                __Vfunc_aes128_encrypt_counter__45__s[4U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[4U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(4U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 5U;
                __Vfunc_aes128_encrypt_counter__45__s[5U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[5U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(5U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 6U;
                __Vfunc_aes128_encrypt_counter__45__s[6U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[6U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(6U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 7U;
                __Vfunc_aes128_encrypt_counter__45__s[7U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[7U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(7U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 8U;
                __Vfunc_aes128_encrypt_counter__45__s[8U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[8U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(8U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 9U;
                __Vfunc_aes128_encrypt_counter__45__s[9U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[9U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(9U) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 0x0000000aU;
                __Vfunc_aes128_encrypt_counter__45__s[10U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[10U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(0x0000000aU) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 0x0000000bU;
                __Vfunc_aes128_encrypt_counter__45__s[11U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[11U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(0x0000000bU) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 0x0000000cU;
                __Vfunc_aes128_encrypt_counter__45__s[12U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[12U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(0x0000000cU) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 0x0000000dU;
                __Vfunc_aes128_encrypt_counter__45__s[13U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[13U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(0x0000000dU) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 0x0000000eU;
                __Vfunc_aes128_encrypt_counter__45__s[14U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[14U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(0x0000000eU) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 0x0000000fU;
                __Vfunc_aes128_encrypt_counter__45__s[15U] 
                    = (__Vfunc_aes128_encrypt_counter__45__s[15U] 
                       ^ __Vfunc_aes128_encrypt_counter__45__round_key.at(
                                                                          ((IData)(0x0000000fU) 
                                                                           + 
                                                                           (__Vfunc_aes128_encrypt_counter__45__r 
                                                                            << 4U))));
                __Vfunc_aes128_encrypt_counter__45__i = 0x00000010U;
                __Vfunc_aes128_encrypt_counter__45__r 
                    = ((IData)(1U) + __Vfunc_aes128_encrypt_counter__45__r);
            }
            __Vfunc_aes128_encrypt_counter__45__result[0U] = 0U;
            __Vfunc_aes128_encrypt_counter__45__result[1U] = 0U;
            __Vfunc_aes128_encrypt_counter__45__result[2U] = 0U;
            __Vfunc_aes128_encrypt_counter__45__result[3U] = 0U;
            __Vfunc_aes128_encrypt_counter__45__i = 0U;
            __Vfunc_aes128_encrypt_counter__45__result[0U] 
                = ((0xffffff00U & __Vfunc_aes128_encrypt_counter__45__result[0U]) 
                   | __Vfunc_aes128_encrypt_counter__45__s[0U]);
            __Vfunc_aes128_encrypt_counter__45__i = 1U;
            __Vfunc_aes128_encrypt_counter__45__result[0U] 
                = ((0xffff00ffU & __Vfunc_aes128_encrypt_counter__45__result[0U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[1U]) 
                      << 8U));
            __Vfunc_aes128_encrypt_counter__45__i = 2U;
            __Vfunc_aes128_encrypt_counter__45__result[0U] 
                = ((0xff00ffffU & __Vfunc_aes128_encrypt_counter__45__result[0U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[2U]) 
                      << 0x00000010U));
            __Vfunc_aes128_encrypt_counter__45__i = 3U;
            __Vfunc_aes128_encrypt_counter__45__result[0U] 
                = ((0x00ffffffU & __Vfunc_aes128_encrypt_counter__45__result[0U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[3U]) 
                      << 0x00000018U));
            __Vfunc_aes128_encrypt_counter__45__i = 4U;
            __Vfunc_aes128_encrypt_counter__45__result[1U] 
                = ((0xffffff00U & __Vfunc_aes128_encrypt_counter__45__result[1U]) 
                   | __Vfunc_aes128_encrypt_counter__45__s[4U]);
            __Vfunc_aes128_encrypt_counter__45__i = 5U;
            __Vfunc_aes128_encrypt_counter__45__result[1U] 
                = ((0xffff00ffU & __Vfunc_aes128_encrypt_counter__45__result[1U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[5U]) 
                      << 8U));
            __Vfunc_aes128_encrypt_counter__45__i = 6U;
            __Vfunc_aes128_encrypt_counter__45__result[1U] 
                = ((0xff00ffffU & __Vfunc_aes128_encrypt_counter__45__result[1U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[6U]) 
                      << 0x00000010U));
            __Vfunc_aes128_encrypt_counter__45__i = 7U;
            __Vfunc_aes128_encrypt_counter__45__result[1U] 
                = ((0x00ffffffU & __Vfunc_aes128_encrypt_counter__45__result[1U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[7U]) 
                      << 0x00000018U));
            __Vfunc_aes128_encrypt_counter__45__i = 8U;
            __Vfunc_aes128_encrypt_counter__45__result[2U] 
                = ((0xffffff00U & __Vfunc_aes128_encrypt_counter__45__result[2U]) 
                   | __Vfunc_aes128_encrypt_counter__45__s[8U]);
            __Vfunc_aes128_encrypt_counter__45__i = 9U;
            __Vfunc_aes128_encrypt_counter__45__result[2U] 
                = ((0xffff00ffU & __Vfunc_aes128_encrypt_counter__45__result[2U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[9U]) 
                      << 8U));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000aU;
            __Vfunc_aes128_encrypt_counter__45__result[2U] 
                = ((0xff00ffffU & __Vfunc_aes128_encrypt_counter__45__result[2U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[10U]) 
                      << 0x00000010U));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000bU;
            __Vfunc_aes128_encrypt_counter__45__result[2U] 
                = ((0x00ffffffU & __Vfunc_aes128_encrypt_counter__45__result[2U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[11U]) 
                      << 0x00000018U));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000cU;
            __Vfunc_aes128_encrypt_counter__45__result[3U] 
                = ((0xffffff00U & __Vfunc_aes128_encrypt_counter__45__result[3U]) 
                   | __Vfunc_aes128_encrypt_counter__45__s[12U]);
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000dU;
            __Vfunc_aes128_encrypt_counter__45__result[3U] 
                = ((0xffff00ffU & __Vfunc_aes128_encrypt_counter__45__result[3U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[13U]) 
                      << 8U));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000eU;
            __Vfunc_aes128_encrypt_counter__45__result[3U] 
                = ((0xff00ffffU & __Vfunc_aes128_encrypt_counter__45__result[3U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[14U]) 
                      << 0x00000010U));
            __Vfunc_aes128_encrypt_counter__45__i = 0x0000000fU;
            __Vfunc_aes128_encrypt_counter__45__result[3U] 
                = ((0x00ffffffU & __Vfunc_aes128_encrypt_counter__45__result[3U]) 
                   | ((IData)(__Vfunc_aes128_encrypt_counter__45__s[15U]) 
                      << 0x00000018U));
            __Vfunc_aes128_encrypt_counter__45__i = 0x00000010U;
            __Vfunc_aes128_encrypt_counter__45__Vfuncout[0U] 
                = __Vfunc_aes128_encrypt_counter__45__result[0U];
            __Vfunc_aes128_encrypt_counter__45__Vfuncout[1U] 
                = __Vfunc_aes128_encrypt_counter__45__result[1U];
            __Vfunc_aes128_encrypt_counter__45__Vfuncout[2U] 
                = __Vfunc_aes128_encrypt_counter__45__result[2U];
            __Vfunc_aes128_encrypt_counter__45__Vfuncout[3U] 
                = __Vfunc_aes128_encrypt_counter__45__result[3U];
            __Vtask_aes128_ctr__38__encrypted_counter[0U] 
                = __Vfunc_aes128_encrypt_counter__45__Vfuncout[0U];
            __Vtask_aes128_ctr__38__encrypted_counter[1U] 
                = __Vfunc_aes128_encrypt_counter__45__Vfuncout[1U];
            __Vtask_aes128_ctr__38__encrypted_counter[2U] 
                = __Vfunc_aes128_encrypt_counter__45__Vfuncout[2U];
            __Vtask_aes128_ctr__38__encrypted_counter[3U] 
                = __Vfunc_aes128_encrypt_counter__45__Vfuncout[3U];
            __Vtask_aes128_ctr__38__i = 0U;
            while ((VL_GTS_III(32, 0x00000010U, __Vtask_aes128_ctr__38__i) 
                    & VL_LTS_III(32, (__Vtask_aes128_ctr__38__pos 
                                      + __Vtask_aes128_ctr__38__i), __Vtask_aes128_ctr__38__out_len))) {
                __Vtask_aes128_ctr__38__stream.atWrite(
                                                       (__Vtask_aes128_ctr__38__pos 
                                                        + __Vtask_aes128_ctr__38__i)) 
                    = (0x000000ffU & (((0U == (0x0000001fU 
                                               & VL_MULS_III(32, (IData)(8U), __Vtask_aes128_ctr__38__i)))
                                        ? 0U : (__Vtask_aes128_ctr__38__encrypted_counter
                                                [(((IData)(7U) 
                                                   + 
                                                   (0x0000007fU 
                                                    & VL_MULS_III(32, (IData)(8U), __Vtask_aes128_ctr__38__i))) 
                                                  >> 5U)] 
                                                << 
                                                ((IData)(0x00000020U) 
                                                 - 
                                                 (0x0000001fU 
                                                  & VL_MULS_III(32, (IData)(8U), __Vtask_aes128_ctr__38__i))))) 
                                      | (__Vtask_aes128_ctr__38__encrypted_counter
                                         [(3U & (VL_MULS_III(32, (IData)(8U), __Vtask_aes128_ctr__38__i) 
                                                 >> 5U))] 
                                         >> (0x0000001fU 
                                             & VL_MULS_III(32, (IData)(8U), __Vtask_aes128_ctr__38__i)))));
                __Vtask_aes128_ctr__38__i = ((IData)(1U) 
                                             + __Vtask_aes128_ctr__38__i);
            }
            __Vtask_aes128_ctr__38__pos = ((IData)(0x00000010U) 
                                           + __Vtask_aes128_ctr__38__pos);
            __Vtask_aes128_ctr__38__value = ((IData)(1U) 
                                             + __Vtask_aes128_ctr__38__value);
        }
        __Vtask_expand_p1_p2__30__stream = __Vtask_aes128_ctr__38__stream;
        __Vtask_decode_bitsliced_matrix__55__m = __Vtask_expand_p1_p2__30__m;
        __Vtask_decode_bitsliced_matrix__55__vector_count 
            = __Vtask_expand_p1_p2__30__p1_vecs;
        __Vtask_decode_bitsliced_matrix__55__byte_offset = 0U;
        __Vtask_decode_bitsliced_matrix__55__packed_data 
            = __Vtask_expand_p1_p2__30__stream;
        __Vtask_decode_bitsliced_matrix__55__decoded.clear();
        __Vtask_decode_bitsliced_matrix__55__decoded.atDefault() = 0;
        __Vtask_decode_bitsliced_matrix__55__vector_i = 0U;
        __Vtask_decode_bitsliced_matrix__55__element_i = 0U;
        __Vtask_decode_bitsliced_matrix__55__legs = 0U;
        __Vtask_decode_bitsliced_matrix__55__leg_i = 0U;
        __Vtask_decode_bitsliced_matrix__55__bit_i = 0U;
        __Vtask_decode_bitsliced_matrix__55__packed_bit = 0U;
        __Vtask_decode_bitsliced_matrix__55__decoded.renew(
                                                           VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__55__vector_count, __Vtask_decode_bitsliced_matrix__55__m));
        __Vtask_decode_bitsliced_matrix__55__legs = 
            VL_DIVS_III(32, __Vtask_decode_bitsliced_matrix__55__m, (IData)(0x00000020U));
        __Vtask_decode_bitsliced_matrix__55__vector_i = 0U;
        while (VL_LTS_III(32, __Vtask_decode_bitsliced_matrix__55__vector_i, __Vtask_decode_bitsliced_matrix__55__vector_count)) {
            __Vtask_decode_bitsliced_matrix__55__element_i = 0U;
            while (VL_LTS_III(32, __Vtask_decode_bitsliced_matrix__55__element_i, __Vtask_decode_bitsliced_matrix__55__m)) {
                __Vtask_decode_bitsliced_matrix__55__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__55__element_i)) = 0U;
                __Vtask_decode_bitsliced_matrix__55__leg_i 
                    = VL_DIVS_III(32, __Vtask_decode_bitsliced_matrix__55__element_i, (IData)(0x00000020U));
                __Vtask_decode_bitsliced_matrix__55__bit_i 
                    = VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__55__element_i, (IData)(0x00000020U));
                __Vtask_decode_bitsliced_matrix__55__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__55__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__55__vector_i, __Vtask_decode_bitsliced_matrix__55__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), __Vtask_decode_bitsliced_matrix__55__leg_i)) 
                       + __Vtask_decode_bitsliced_matrix__55__bit_i);
                __Vtask_decode_bitsliced_matrix__55__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__55__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                       | (1U & VL_SHIFTR_III(4,32,32, __Vtask_decode_bitsliced_matrix__55__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__55__packed_bit 
                                                                                >> 3U)), 
                                             VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__55__packed_bit, (IData)(8U)))));
                __Vtask_decode_bitsliced_matrix__55__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__55__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__55__vector_i, __Vtask_decode_bitsliced_matrix__55__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (__Vtask_decode_bitsliced_matrix__55__legs 
                                       + __Vtask_decode_bitsliced_matrix__55__leg_i))) 
                       + __Vtask_decode_bitsliced_matrix__55__bit_i);
                __Vtask_decode_bitsliced_matrix__55__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__55__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                       | (2U & (VL_SHIFTR_III(32,32,32, __Vtask_decode_bitsliced_matrix__55__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__55__packed_bit 
                                                                                >> 3U)), 
                                              VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__55__packed_bit, (IData)(8U))) 
                                << 1U)));
                __Vtask_decode_bitsliced_matrix__55__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__55__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__55__vector_i, __Vtask_decode_bitsliced_matrix__55__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (VL_MULS_III(32, (IData)(2U), __Vtask_decode_bitsliced_matrix__55__legs) 
                                       + __Vtask_decode_bitsliced_matrix__55__leg_i))) 
                       + __Vtask_decode_bitsliced_matrix__55__bit_i);
                __Vtask_decode_bitsliced_matrix__55__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__55__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                       | (4U & (VL_SHIFTR_III(32,32,32, __Vtask_decode_bitsliced_matrix__55__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__55__packed_bit 
                                                                                >> 3U)), 
                                              VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__55__packed_bit, (IData)(8U))) 
                                << 2U)));
                __Vtask_decode_bitsliced_matrix__55__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__55__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__55__vector_i, __Vtask_decode_bitsliced_matrix__55__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (VL_MULS_III(32, (IData)(3U), __Vtask_decode_bitsliced_matrix__55__legs) 
                                       + __Vtask_decode_bitsliced_matrix__55__leg_i))) 
                       + __Vtask_decode_bitsliced_matrix__55__bit_i);
                __Vtask_decode_bitsliced_matrix__55__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__55__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__55__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__55__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__55__element_i)) 
                       | (8U & (VL_SHIFTR_III(32,32,32, __Vtask_decode_bitsliced_matrix__55__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__55__packed_bit 
                                                                                >> 3U)), 
                                              VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__55__packed_bit, (IData)(8U))) 
                                << 3U)));
                __Vtask_decode_bitsliced_matrix__55__element_i 
                    = ((IData)(1U) + __Vtask_decode_bitsliced_matrix__55__element_i);
            }
            __Vtask_decode_bitsliced_matrix__55__vector_i 
                = ((IData)(1U) + __Vtask_decode_bitsliced_matrix__55__vector_i);
        }
        __Vtask_expand_p1_p2__30__p1 = __Vtask_decode_bitsliced_matrix__55__decoded;
        __Vfunc_mayo_p1_bytes__56__p = __Vtask_expand_p1_p2__30__parameter_set;
        __Vfunc_mayo_p1_bytes__56__Vfuncout = 0U;
        __Vfunc_mayo_p1_bytes__56__Vfuncout = ((1U 
                                                == __Vfunc_mayo_p1_bytes__56__p)
                                                ? 0x0000d5e0U
                                                : (
                                                   (2U 
                                                    == __Vfunc_mayo_p1_bytes__56__p)
                                                    ? 0x0000e4c0U
                                                    : 
                                                   ((3U 
                                                     == __Vfunc_mayo_p1_bytes__56__p)
                                                     ? 0x0002eef0U
                                                     : 
                                                    ((5U 
                                                      == __Vfunc_mayo_p1_bytes__56__p)
                                                      ? 0x00073540U
                                                      : 0U))));
        __Vtask_expand_p1_p2__30____VlefCall_2__mayo_p1_bytes 
            = __Vfunc_mayo_p1_bytes__56__Vfuncout;
        __Vtask_decode_bitsliced_matrix__57__m = __Vtask_expand_p1_p2__30__m;
        __Vtask_decode_bitsliced_matrix__57__vector_count 
            = __Vtask_expand_p1_p2__30__p2_vecs;
        __Vtask_decode_bitsliced_matrix__57__byte_offset 
            = __Vtask_expand_p1_p2__30____VlefCall_2__mayo_p1_bytes;
        __Vtask_decode_bitsliced_matrix__57__packed_data 
            = __Vtask_expand_p1_p2__30__stream;
        __Vtask_decode_bitsliced_matrix__57__decoded.clear();
        __Vtask_decode_bitsliced_matrix__57__decoded.atDefault() = 0;
        __Vtask_decode_bitsliced_matrix__57__vector_i = 0U;
        __Vtask_decode_bitsliced_matrix__57__element_i = 0U;
        __Vtask_decode_bitsliced_matrix__57__legs = 0U;
        __Vtask_decode_bitsliced_matrix__57__leg_i = 0U;
        __Vtask_decode_bitsliced_matrix__57__bit_i = 0U;
        __Vtask_decode_bitsliced_matrix__57__packed_bit = 0U;
        __Vtask_decode_bitsliced_matrix__57__decoded.renew(
                                                           VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__57__vector_count, __Vtask_decode_bitsliced_matrix__57__m));
        __Vtask_decode_bitsliced_matrix__57__legs = 
            VL_DIVS_III(32, __Vtask_decode_bitsliced_matrix__57__m, (IData)(0x00000020U));
        __Vtask_decode_bitsliced_matrix__57__vector_i = 0U;
        while (VL_LTS_III(32, __Vtask_decode_bitsliced_matrix__57__vector_i, __Vtask_decode_bitsliced_matrix__57__vector_count)) {
            __Vtask_decode_bitsliced_matrix__57__element_i = 0U;
            while (VL_LTS_III(32, __Vtask_decode_bitsliced_matrix__57__element_i, __Vtask_decode_bitsliced_matrix__57__m)) {
                __Vtask_decode_bitsliced_matrix__57__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__57__element_i)) = 0U;
                __Vtask_decode_bitsliced_matrix__57__leg_i 
                    = VL_DIVS_III(32, __Vtask_decode_bitsliced_matrix__57__element_i, (IData)(0x00000020U));
                __Vtask_decode_bitsliced_matrix__57__bit_i 
                    = VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__57__element_i, (IData)(0x00000020U));
                __Vtask_decode_bitsliced_matrix__57__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__57__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__57__vector_i, __Vtask_decode_bitsliced_matrix__57__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), __Vtask_decode_bitsliced_matrix__57__leg_i)) 
                       + __Vtask_decode_bitsliced_matrix__57__bit_i);
                __Vtask_decode_bitsliced_matrix__57__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__57__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                       | (1U & VL_SHIFTR_III(4,32,32, __Vtask_decode_bitsliced_matrix__57__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__57__packed_bit 
                                                                                >> 3U)), 
                                             VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__57__packed_bit, (IData)(8U)))));
                __Vtask_decode_bitsliced_matrix__57__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__57__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__57__vector_i, __Vtask_decode_bitsliced_matrix__57__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (__Vtask_decode_bitsliced_matrix__57__legs 
                                       + __Vtask_decode_bitsliced_matrix__57__leg_i))) 
                       + __Vtask_decode_bitsliced_matrix__57__bit_i);
                __Vtask_decode_bitsliced_matrix__57__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__57__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                       | (2U & (VL_SHIFTR_III(32,32,32, __Vtask_decode_bitsliced_matrix__57__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__57__packed_bit 
                                                                                >> 3U)), 
                                              VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__57__packed_bit, (IData)(8U))) 
                                << 1U)));
                __Vtask_decode_bitsliced_matrix__57__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__57__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__57__vector_i, __Vtask_decode_bitsliced_matrix__57__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (VL_MULS_III(32, (IData)(2U), __Vtask_decode_bitsliced_matrix__57__legs) 
                                       + __Vtask_decode_bitsliced_matrix__57__leg_i))) 
                       + __Vtask_decode_bitsliced_matrix__57__bit_i);
                __Vtask_decode_bitsliced_matrix__57__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__57__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                       | (4U & (VL_SHIFTR_III(32,32,32, __Vtask_decode_bitsliced_matrix__57__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__57__packed_bit 
                                                                                >> 3U)), 
                                              VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__57__packed_bit, (IData)(8U))) 
                                << 2U)));
                __Vtask_decode_bitsliced_matrix__57__packed_bit 
                    = (((VL_MULS_III(32, (IData)(8U), __Vtask_decode_bitsliced_matrix__57__byte_offset) 
                         + VL_MULS_III(32, (IData)(4U), 
                                       VL_MULS_III(32, __Vtask_decode_bitsliced_matrix__57__vector_i, __Vtask_decode_bitsliced_matrix__57__m))) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (VL_MULS_III(32, (IData)(3U), __Vtask_decode_bitsliced_matrix__57__legs) 
                                       + __Vtask_decode_bitsliced_matrix__57__leg_i))) 
                       + __Vtask_decode_bitsliced_matrix__57__bit_i);
                __Vtask_decode_bitsliced_matrix__57__decoded.atWrite(
                                                                     ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                       * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                      + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                    = (__Vtask_decode_bitsliced_matrix__57__decoded.at(
                                                                       ((__Vtask_decode_bitsliced_matrix__57__vector_i 
                                                                         * __Vtask_decode_bitsliced_matrix__57__m) 
                                                                        + __Vtask_decode_bitsliced_matrix__57__element_i)) 
                       | (8U & (VL_SHIFTR_III(32,32,32, __Vtask_decode_bitsliced_matrix__57__packed_data.at(
                                                                                (__Vtask_decode_bitsliced_matrix__57__packed_bit 
                                                                                >> 3U)), 
                                              VL_MODDIVS_III(32, __Vtask_decode_bitsliced_matrix__57__packed_bit, (IData)(8U))) 
                                << 3U)));
                __Vtask_decode_bitsliced_matrix__57__element_i 
                    = ((IData)(1U) + __Vtask_decode_bitsliced_matrix__57__element_i);
            }
            __Vtask_decode_bitsliced_matrix__57__vector_i 
                = ((IData)(1U) + __Vtask_decode_bitsliced_matrix__57__vector_i);
        }
        __Vtask_expand_p1_p2__30__p2 = __Vtask_decode_bitsliced_matrix__57__decoded;
        __Vtask_mayo_keypair_from_seed__3__p1 = __Vtask_expand_p1_p2__30__p1;
        __Vtask_mayo_keypair_from_seed__3__p2 = __Vtask_expand_p1_p2__30__p2;
        __Vtask_compute_p3_upper__58__oil = __Vtask_mayo_keypair_from_seed__3__oil;
        __Vtask_compute_p3_upper__58__p2 = __Vtask_mayo_keypair_from_seed__3__p2;
        __Vtask_compute_p3_upper__58__p1 = __Vtask_mayo_keypair_from_seed__3__p1;
        __Vtask_compute_p3_upper__58__parameter_set 
            = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vtask_compute_p3_upper__58__p3_upper.clear();
        __Vtask_compute_p3_upper__58__p3_upper.atDefault() = 0;
        __Vtask_compute_p3_upper__58__po.clear();
        __Vtask_compute_p3_upper__58__po.atDefault() = 0;
        __Vtask_compute_p3_upper__58__full.clear();
        __Vtask_compute_p3_upper__58__full.atDefault() = 0;
        __Vtask_compute_p3_upper__58__m = 0U;
        __Vtask_compute_p3_upper__58__v = 0U;
        __Vtask_compute_p3_upper__58__o = 0U;
        __Vtask_compute_p3_upper__58__r = 0U;
        __Vtask_compute_p3_upper__58__c = 0U;
        __Vtask_compute_p3_upper__58__j = 0U;
        __Vtask_compute_p3_upper__58__q = 0U;
        __Vtask_compute_p3_upper__58__base = 0U;
        __Vfunc_mayo_m__59__p = __Vtask_compute_p3_upper__58__parameter_set;
        __Vfunc_mayo_m__59__Vfuncout = 0U;
        __Vfunc_mayo_m__59__Vfuncout = (((1U == __Vfunc_mayo_m__59__p) 
                                         || (2U == __Vfunc_mayo_m__59__p))
                                         ? 0x00000040U
                                         : ((3U == __Vfunc_mayo_m__59__p)
                                             ? 0x00000060U
                                             : ((5U 
                                                 == __Vfunc_mayo_m__59__p)
                                                 ? 0x00000080U
                                                 : 0U)));
        __Vtask_compute_p3_upper__58__m = __Vfunc_mayo_m__59__Vfuncout;
        __Vfunc_mayo_v__60__p = __Vtask_compute_p3_upper__58__parameter_set;
        __Vfunc_mayo_v__60__Vfuncout = 0U;
        __Vfunc_mayo_n__61__p = __Vfunc_mayo_v__60__p;
        __Vfunc_mayo_n__61__Vfuncout = 0U;
        __Vfunc_mayo_n__61__Vfuncout = ((1U == __Vfunc_mayo_n__61__p)
                                         ? 0x00000042U
                                         : ((2U == __Vfunc_mayo_n__61__p)
                                             ? 0x0000004eU
                                             : ((3U 
                                                 == __Vfunc_mayo_n__61__p)
                                                 ? 0x00000063U
                                                 : 
                                                ((5U 
                                                  == __Vfunc_mayo_n__61__p)
                                                  ? 0x00000085U
                                                  : 0U))));
        __Vfunc_mayo_v__60____VlefCall_0__mayo_n = __Vfunc_mayo_n__61__Vfuncout;
        __Vfunc_mayo_o__62__p = __Vfunc_mayo_v__60__p;
        __Vfunc_mayo_o__62__Vfuncout = 0U;
        __Vfunc_mayo_o__62__Vfuncout = ((1U == __Vfunc_mayo_o__62__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__62__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__62__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__62__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vfunc_mayo_v__60____VlefCall_1__mayo_o = __Vfunc_mayo_o__62__Vfuncout;
        __Vfunc_mayo_v__60__Vfuncout = (__Vfunc_mayo_v__60____VlefCall_0__mayo_n 
                                        - __Vfunc_mayo_v__60____VlefCall_1__mayo_o);
        __Vtask_compute_p3_upper__58__v = __Vfunc_mayo_v__60__Vfuncout;
        __Vfunc_mayo_o__63__p = __Vtask_compute_p3_upper__58__parameter_set;
        __Vfunc_mayo_o__63__Vfuncout = 0U;
        __Vfunc_mayo_o__63__Vfuncout = ((1U == __Vfunc_mayo_o__63__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__63__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__63__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__63__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vtask_compute_p3_upper__58__o = __Vfunc_mayo_o__63__Vfuncout;
        __Vtask_compute_p3_upper__58__po.renew(VL_MULS_III(32, 
                                                           VL_MULS_III(32, __Vtask_compute_p3_upper__58__v, __Vtask_compute_p3_upper__58__o), __Vtask_compute_p3_upper__58__m));
        __Vtask_compute_p3_upper__58__q = 0U;
        while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__q, __Vtask_compute_p3_upper__58__po.size())) {
            __Vtask_compute_p3_upper__58__po.atWrite(__Vtask_compute_p3_upper__58__q) 
                = __Vtask_compute_p3_upper__58__p2.at(__Vtask_compute_p3_upper__58__q);
            __Vtask_compute_p3_upper__58__q = ((IData)(1U) 
                                               + __Vtask_compute_p3_upper__58__q);
        }
        __Vtask_compute_p3_upper__58__r = 0U;
        while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__r, __Vtask_compute_p3_upper__58__v)) {
            __Vtask_compute_p3_upper__58__c = __Vtask_compute_p3_upper__58__r;
            while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__c, __Vtask_compute_p3_upper__58__v)) {
                __Vfunc_tri_index__64__col = __Vtask_compute_p3_upper__58__c;
                __Vfunc_tri_index__64__row = __Vtask_compute_p3_upper__58__r;
                __Vfunc_tri_index__64__size = __Vtask_compute_p3_upper__58__v;
                __Vfunc_tri_index__64__Vfuncout = 0U;
                __Vfunc_tri_index__64__Vfuncout = (
                                                   (VL_MULS_III(32, __Vfunc_tri_index__64__row, __Vfunc_tri_index__64__size) 
                                                    - 
                                                    VL_DIVS_III(32, 
                                                                VL_MULS_III(32, __Vfunc_tri_index__64__row, 
                                                                            (__Vfunc_tri_index__64__row 
                                                                             - (IData)(1U))), (IData)(2U))) 
                                                   + 
                                                   (__Vfunc_tri_index__64__col 
                                                    - __Vfunc_tri_index__64__row));
                __Vtask_compute_p3_upper__58____VlefCall_0__tri_index 
                    = __Vfunc_tri_index__64__Vfuncout;
                __Vtask_compute_p3_upper__58__base 
                    = VL_MULS_III(32, __Vtask_compute_p3_upper__58____VlefCall_0__tri_index, __Vtask_compute_p3_upper__58__m);
                __Vtask_compute_p3_upper__58__j = 0U;
                while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__j, __Vtask_compute_p3_upper__58__o)) {
                    __Vtask_compute_p3_upper__58__q = 0U;
                    while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__q, __Vtask_compute_p3_upper__58__m)) {
                        __Vfunc_gf16_mul__65__b = __Vtask_compute_p3_upper__58__oil.at(
                                                                                ((__Vtask_compute_p3_upper__58__c 
                                                                                * __Vtask_compute_p3_upper__58__o) 
                                                                                + __Vtask_compute_p3_upper__58__j));
                        __Vfunc_gf16_mul__65__a = __Vtask_compute_p3_upper__58__p1.at(
                                                                                (__Vtask_compute_p3_upper__58__base 
                                                                                + __Vtask_compute_p3_upper__58__q));
                        __Vfunc_gf16_mul__65__Vfuncout = 0;
                        __Vfunc_gf16_mul__65__Vfuncout 
                            = ((8U & (IData)(__Vfunc_gf16_mul__65__a))
                                ? ((4U & (IData)(__Vfunc_gf16_mul__65__a))
                                    ? ((2U & (IData)(__Vfunc_gf16_mul__65__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 8U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 1U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 9U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 4U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 9U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 0x0dU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 3U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 2U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 1U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 0x0fU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 0x0aU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 5U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 0U))))))
                                    : ((2U & (IData)(__Vfunc_gf16_mul__65__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 0x0dU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 7U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 0x0aU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 1U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 0x0fU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 0x0eU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 6U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 4U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 2U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 0x0aU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 0x0cU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 6U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 0U)))))))
                                : ((4U & (IData)(__Vfunc_gf16_mul__65__a))
                                    ? ((2U & (IData)(__Vfunc_gf16_mul__65__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 2U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 0x0dU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 0x0fU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 0x0eU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 5U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 0x0bU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 9U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 0x0eU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 7U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 5U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 6U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 3U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0cU
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 0U))))))
                                    : ((2U & (IData)(__Vfunc_gf16_mul__65__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 4U
                                                      : 7U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 8U
                                                      : 0x0bU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 0x0cU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 0x0bU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 3U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0eU
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0aU
                                                      : 8U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 6U
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 2U
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__65__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__65__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0fU
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0dU
                                                      : 0x0cU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 0x0bU
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 9U
                                                      : 8U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__65__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 7U
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 5U
                                                      : 4U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__65__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 3U
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__65__b))
                                                      ? 1U
                                                      : 0U))))
                                            : 0U))));
                        __Vtask_compute_p3_upper__58____VlefCall_1__gf16_mul 
                            = __Vfunc_gf16_mul__65__Vfuncout;
                        __Vtask_compute_p3_upper__58__po.atWrite(
                                                                 ((((__Vtask_compute_p3_upper__58__r 
                                                                     * __Vtask_compute_p3_upper__58__o) 
                                                                    + __Vtask_compute_p3_upper__58__j) 
                                                                   * __Vtask_compute_p3_upper__58__m) 
                                                                  + __Vtask_compute_p3_upper__58__q)) 
                            = (__Vtask_compute_p3_upper__58__po.at(
                                                                   ((((__Vtask_compute_p3_upper__58__r 
                                                                       * __Vtask_compute_p3_upper__58__o) 
                                                                      + __Vtask_compute_p3_upper__58__j) 
                                                                     * __Vtask_compute_p3_upper__58__m) 
                                                                    + __Vtask_compute_p3_upper__58__q)) 
                               ^ (IData)(__Vtask_compute_p3_upper__58____VlefCall_1__gf16_mul));
                        __Vtask_compute_p3_upper__58__q 
                            = ((IData)(1U) + __Vtask_compute_p3_upper__58__q);
                    }
                    __Vtask_compute_p3_upper__58__j 
                        = ((IData)(1U) + __Vtask_compute_p3_upper__58__j);
                }
                __Vtask_compute_p3_upper__58__c = ((IData)(1U) 
                                                   + __Vtask_compute_p3_upper__58__c);
            }
            __Vtask_compute_p3_upper__58__r = ((IData)(1U) 
                                               + __Vtask_compute_p3_upper__58__r);
        }
        __Vtask_compute_p3_upper__58__full.renew(VL_MULS_III(32, 
                                                             VL_MULS_III(32, __Vtask_compute_p3_upper__58__o, __Vtask_compute_p3_upper__58__o), __Vtask_compute_p3_upper__58__m));
        __Vtask_compute_p3_upper__58__q = 0U;
        while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__q, __Vtask_compute_p3_upper__58__full.size())) {
            __Vtask_compute_p3_upper__58__full.atWrite(__Vtask_compute_p3_upper__58__q) = 0U;
            __Vtask_compute_p3_upper__58__q = ((IData)(1U) 
                                               + __Vtask_compute_p3_upper__58__q);
        }
        __Vtask_compute_p3_upper__58__r = 0U;
        while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__r, __Vtask_compute_p3_upper__58__o)) {
            __Vtask_compute_p3_upper__58__c = 0U;
            while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__c, __Vtask_compute_p3_upper__58__o)) {
                __Vtask_compute_p3_upper__58__j = 0U;
                while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__j, __Vtask_compute_p3_upper__58__v)) {
                    __Vtask_compute_p3_upper__58__q = 0U;
                    while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__q, __Vtask_compute_p3_upper__58__m)) {
                        __Vfunc_gf16_mul__66__b = __Vtask_compute_p3_upper__58__po.at(
                                                                                ((((__Vtask_compute_p3_upper__58__j 
                                                                                * __Vtask_compute_p3_upper__58__o) 
                                                                                + __Vtask_compute_p3_upper__58__c) 
                                                                                * __Vtask_compute_p3_upper__58__m) 
                                                                                + __Vtask_compute_p3_upper__58__q));
                        __Vfunc_gf16_mul__66__a = __Vtask_compute_p3_upper__58__oil.at(
                                                                                ((__Vtask_compute_p3_upper__58__j 
                                                                                * __Vtask_compute_p3_upper__58__o) 
                                                                                + __Vtask_compute_p3_upper__58__r));
                        __Vfunc_gf16_mul__66__Vfuncout = 0;
                        __Vfunc_gf16_mul__66__Vfuncout 
                            = ((8U & (IData)(__Vfunc_gf16_mul__66__a))
                                ? ((4U & (IData)(__Vfunc_gf16_mul__66__a))
                                    ? ((2U & (IData)(__Vfunc_gf16_mul__66__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 8U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 1U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 9U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 4U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 9U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 0x0dU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 3U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 2U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 1U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 0x0fU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 0x0aU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 5U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 0U))))))
                                    : ((2U & (IData)(__Vfunc_gf16_mul__66__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 0x0dU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 7U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 0x0aU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 1U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 0x0fU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 0x0eU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 6U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 4U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 2U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 0x0aU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 0x0cU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 5U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 6U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 0U)))))))
                                : ((4U & (IData)(__Vfunc_gf16_mul__66__a))
                                    ? ((2U & (IData)(__Vfunc_gf16_mul__66__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 2U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 0x0dU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 0x0fU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 0x0eU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 9U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 5U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 0x0bU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 9U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 0x0eU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 7U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 5U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 6U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 0x0bU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 3U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0cU
                                                      : 8U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 0U))))))
                                    : ((2U & (IData)(__Vfunc_gf16_mul__66__a))
                                        ? ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 1U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 4U
                                                      : 7U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 0x0dU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 8U
                                                      : 0x0bU)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 0x0cU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 0U))))
                                            : ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 0x0fU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 0x0bU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 7U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 3U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0eU
                                                      : 0x0cU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0aU
                                                      : 8U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 6U
                                                      : 4U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 2U
                                                      : 0U)))))
                                        : ((1U & (IData)(__Vfunc_gf16_mul__66__a))
                                            ? ((8U 
                                                & (IData)(__Vfunc_gf16_mul__66__b))
                                                ? (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0fU
                                                      : 0x0eU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0dU
                                                      : 0x0cU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 0x0bU
                                                      : 0x0aU)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 9U
                                                      : 8U)))
                                                : (
                                                   (4U 
                                                    & (IData)(__Vfunc_gf16_mul__66__b))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 7U
                                                      : 6U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 5U
                                                      : 4U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_gf16_mul__66__b))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 3U
                                                      : 2U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_gf16_mul__66__b))
                                                      ? 1U
                                                      : 0U))))
                                            : 0U))));
                        __Vtask_compute_p3_upper__58____VlefCall_2__gf16_mul 
                            = __Vfunc_gf16_mul__66__Vfuncout;
                        __Vtask_compute_p3_upper__58__full.atWrite(
                                                                   ((((__Vtask_compute_p3_upper__58__r 
                                                                       * __Vtask_compute_p3_upper__58__o) 
                                                                      + __Vtask_compute_p3_upper__58__c) 
                                                                     * __Vtask_compute_p3_upper__58__m) 
                                                                    + __Vtask_compute_p3_upper__58__q)) 
                            = (__Vtask_compute_p3_upper__58__full.at(
                                                                     ((((__Vtask_compute_p3_upper__58__r 
                                                                         * __Vtask_compute_p3_upper__58__o) 
                                                                        + __Vtask_compute_p3_upper__58__c) 
                                                                       * __Vtask_compute_p3_upper__58__m) 
                                                                      + __Vtask_compute_p3_upper__58__q)) 
                               ^ (IData)(__Vtask_compute_p3_upper__58____VlefCall_2__gf16_mul));
                        __Vtask_compute_p3_upper__58__q 
                            = ((IData)(1U) + __Vtask_compute_p3_upper__58__q);
                    }
                    __Vtask_compute_p3_upper__58__j 
                        = ((IData)(1U) + __Vtask_compute_p3_upper__58__j);
                }
                __Vtask_compute_p3_upper__58__c = ((IData)(1U) 
                                                   + __Vtask_compute_p3_upper__58__c);
            }
            __Vtask_compute_p3_upper__58__r = ((IData)(1U) 
                                               + __Vtask_compute_p3_upper__58__r);
        }
        __Vtask_compute_p3_upper__58__p3_upper.renew(
                                                     VL_MULS_III(32, 
                                                                 VL_DIVS_III(32, 
                                                                             VL_MULS_III(32, __Vtask_compute_p3_upper__58__o, 
                                                                                ((IData)(1U) 
                                                                                + __Vtask_compute_p3_upper__58__o)), (IData)(2U)), __Vtask_compute_p3_upper__58__m));
        __Vtask_compute_p3_upper__58__r = 0U;
        while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__r, __Vtask_compute_p3_upper__58__o)) {
            __Vtask_compute_p3_upper__58__c = __Vtask_compute_p3_upper__58__r;
            while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__c, __Vtask_compute_p3_upper__58__o)) {
                __Vtask_compute_p3_upper__58__q = 0U;
                while (VL_LTS_III(32, __Vtask_compute_p3_upper__58__q, __Vtask_compute_p3_upper__58__m)) {
                    __Vfunc_tri_index__67__col = __Vtask_compute_p3_upper__58__c;
                    __Vfunc_tri_index__67__row = __Vtask_compute_p3_upper__58__r;
                    __Vfunc_tri_index__67__size = __Vtask_compute_p3_upper__58__o;
                    __Vfunc_tri_index__67__Vfuncout = 0U;
                    __Vfunc_tri_index__67__Vfuncout 
                        = ((VL_MULS_III(32, __Vfunc_tri_index__67__row, __Vfunc_tri_index__67__size) 
                            - VL_DIVS_III(32, VL_MULS_III(32, __Vfunc_tri_index__67__row, 
                                                          (__Vfunc_tri_index__67__row 
                                                           - (IData)(1U))), (IData)(2U))) 
                           + (__Vfunc_tri_index__67__col 
                              - __Vfunc_tri_index__67__row));
                    __Vtask_compute_p3_upper__58____VlefCall_3__tri_index 
                        = __Vfunc_tri_index__67__Vfuncout;
                    __Vtask_compute_p3_upper__58__p3_upper.atWrite(
                                                                   ((__Vtask_compute_p3_upper__58____VlefCall_3__tri_index 
                                                                     * __Vtask_compute_p3_upper__58__m) 
                                                                    + __Vtask_compute_p3_upper__58__q)) 
                        = __Vtask_compute_p3_upper__58__full.at(
                                                                ((((__Vtask_compute_p3_upper__58__r 
                                                                    * __Vtask_compute_p3_upper__58__o) 
                                                                   + __Vtask_compute_p3_upper__58__c) 
                                                                  * __Vtask_compute_p3_upper__58__m) 
                                                                 + __Vtask_compute_p3_upper__58__q));
                    if ((__Vtask_compute_p3_upper__58__r 
                         != __Vtask_compute_p3_upper__58__c)) {
                        __Vfunc_tri_index__68__col 
                            = __Vtask_compute_p3_upper__58__c;
                        __Vfunc_tri_index__68__row 
                            = __Vtask_compute_p3_upper__58__r;
                        __Vfunc_tri_index__68__size 
                            = __Vtask_compute_p3_upper__58__o;
                        __Vfunc_tri_index__68__Vfuncout = 0U;
                        __Vfunc_tri_index__68__Vfuncout 
                            = ((VL_MULS_III(32, __Vfunc_tri_index__68__row, __Vfunc_tri_index__68__size) 
                                - VL_DIVS_III(32, VL_MULS_III(32, __Vfunc_tri_index__68__row, 
                                                              (__Vfunc_tri_index__68__row 
                                                               - (IData)(1U))), (IData)(2U))) 
                               + (__Vfunc_tri_index__68__col 
                                  - __Vfunc_tri_index__68__row));
                        __Vtask_compute_p3_upper__58____VlefCall_4__tri_index 
                            = __Vfunc_tri_index__68__Vfuncout;
                        __Vfunc_tri_index__69__col 
                            = __Vtask_compute_p3_upper__58__c;
                        __Vfunc_tri_index__69__row 
                            = __Vtask_compute_p3_upper__58__r;
                        __Vfunc_tri_index__69__size 
                            = __Vtask_compute_p3_upper__58__o;
                        __Vfunc_tri_index__69__Vfuncout = 0U;
                        __Vfunc_tri_index__69__Vfuncout 
                            = ((VL_MULS_III(32, __Vfunc_tri_index__69__row, __Vfunc_tri_index__69__size) 
                                - VL_DIVS_III(32, VL_MULS_III(32, __Vfunc_tri_index__69__row, 
                                                              (__Vfunc_tri_index__69__row 
                                                               - (IData)(1U))), (IData)(2U))) 
                               + (__Vfunc_tri_index__69__col 
                                  - __Vfunc_tri_index__69__row));
                        __Vtask_compute_p3_upper__58____VlefCall_5__tri_index 
                            = __Vfunc_tri_index__69__Vfuncout;
                        __Vtask_compute_p3_upper__58__p3_upper.atWrite(
                                                                       ((__Vtask_compute_p3_upper__58____VlefCall_5__tri_index 
                                                                         * __Vtask_compute_p3_upper__58__m) 
                                                                        + __Vtask_compute_p3_upper__58__q)) 
                            = (__Vtask_compute_p3_upper__58__p3_upper.at(
                                                                         ((__Vtask_compute_p3_upper__58____VlefCall_4__tri_index 
                                                                           * __Vtask_compute_p3_upper__58__m) 
                                                                          + __Vtask_compute_p3_upper__58__q)) 
                               ^ __Vtask_compute_p3_upper__58__full.at(
                                                                       ((((__Vtask_compute_p3_upper__58__c 
                                                                           * __Vtask_compute_p3_upper__58__o) 
                                                                          + __Vtask_compute_p3_upper__58__r) 
                                                                         * __Vtask_compute_p3_upper__58__m) 
                                                                        + __Vtask_compute_p3_upper__58__q)));
                    }
                    __Vtask_compute_p3_upper__58__q 
                        = ((IData)(1U) + __Vtask_compute_p3_upper__58__q);
                }
                __Vtask_compute_p3_upper__58__c = ((IData)(1U) 
                                                   + __Vtask_compute_p3_upper__58__c);
            }
            __Vtask_compute_p3_upper__58__r = ((IData)(1U) 
                                               + __Vtask_compute_p3_upper__58__r);
        }
        __Vtask_mayo_keypair_from_seed__3__p3 = __Vtask_compute_p3_upper__58__p3_upper;
        __Vfunc_mayo_o__70__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_o__70__Vfuncout = 0U;
        __Vfunc_mayo_o__70__Vfuncout = ((1U == __Vfunc_mayo_o__70__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__70__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__70__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__70__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_5__mayo_o 
            = __Vfunc_mayo_o__70__Vfuncout;
        __Vfunc_mayo_o__71__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_o__71__Vfuncout = 0U;
        __Vfunc_mayo_o__71__Vfuncout = ((1U == __Vfunc_mayo_o__71__p)
                                         ? 8U : ((2U 
                                                  == __Vfunc_mayo_o__71__p)
                                                  ? 0x00000012U
                                                  : 
                                                 ((3U 
                                                   == __Vfunc_mayo_o__71__p)
                                                   ? 0x0000000aU
                                                   : 
                                                  ((5U 
                                                    == __Vfunc_mayo_o__71__p)
                                                    ? 0x0000000cU
                                                    : 0U))));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_6__mayo_o 
            = __Vfunc_mayo_o__71__Vfuncout;
        __Vfunc_mayo_m__72__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_m__72__Vfuncout = 0U;
        __Vfunc_mayo_m__72__Vfuncout = (((1U == __Vfunc_mayo_m__72__p) 
                                         || (2U == __Vfunc_mayo_m__72__p))
                                         ? 0x00000040U
                                         : ((3U == __Vfunc_mayo_m__72__p)
                                             ? 0x00000060U
                                             : ((5U 
                                                 == __Vfunc_mayo_m__72__p)
                                                 ? 0x00000080U
                                                 : 0U)));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_7__mayo_m 
            = __Vfunc_mayo_m__72__Vfuncout;
        __Vtask_encode_bitsliced_matrix__73__m = __Vtask_mayo_keypair_from_seed__3____VlefCall_7__mayo_m;
        __Vtask_encode_bitsliced_matrix__73__vector_count 
            = ((__Vtask_mayo_keypair_from_seed__3____VlefCall_5__mayo_o 
                * ((IData)(1U) + __Vtask_mayo_keypair_from_seed__3____VlefCall_6__mayo_o)) 
               >> 1U);
        __Vtask_encode_bitsliced_matrix__73__decoded 
            = __Vtask_mayo_keypair_from_seed__3__p3;
        __Vtask_encode_bitsliced_matrix__73__packed_data.clear();
        __Vtask_encode_bitsliced_matrix__73__packed_data.atDefault() = 0;
        __Vtask_encode_bitsliced_matrix__73__vector_i = 0U;
        __Vtask_encode_bitsliced_matrix__73__element_i = 0U;
        __Vtask_encode_bitsliced_matrix__73__legs = 0U;
        __Vtask_encode_bitsliced_matrix__73__leg_i = 0U;
        __Vtask_encode_bitsliced_matrix__73__bit_i = 0U;
        __Vtask_encode_bitsliced_matrix__73__packed_bit = 0U;
        __Vtask_encode_bitsliced_matrix__73__i = 0U;
        __Vtask_encode_bitsliced_matrix__73__packed_data.renew(
                                                               VL_DIVS_III(32, 
                                                                           VL_MULS_III(32, __Vtask_encode_bitsliced_matrix__73__vector_count, __Vtask_encode_bitsliced_matrix__73__m), (IData)(2U)));
        __Vtask_encode_bitsliced_matrix__73__i = 0U;
        while (VL_LTS_III(32, __Vtask_encode_bitsliced_matrix__73__i, __Vtask_encode_bitsliced_matrix__73__packed_data.size())) {
            __Vtask_encode_bitsliced_matrix__73__packed_data.atWrite(__Vtask_encode_bitsliced_matrix__73__i) = 0U;
            __Vtask_encode_bitsliced_matrix__73__i 
                = ((IData)(1U) + __Vtask_encode_bitsliced_matrix__73__i);
        }
        __Vtask_encode_bitsliced_matrix__73__legs = 
            VL_DIVS_III(32, __Vtask_encode_bitsliced_matrix__73__m, (IData)(0x00000020U));
        __Vtask_encode_bitsliced_matrix__73__vector_i = 0U;
        while (VL_LTS_III(32, __Vtask_encode_bitsliced_matrix__73__vector_i, __Vtask_encode_bitsliced_matrix__73__vector_count)) {
            __Vtask_encode_bitsliced_matrix__73__element_i = 0U;
            while (VL_LTS_III(32, __Vtask_encode_bitsliced_matrix__73__element_i, __Vtask_encode_bitsliced_matrix__73__m)) {
                __Vtask_encode_bitsliced_matrix__73__leg_i 
                    = VL_DIVS_III(32, __Vtask_encode_bitsliced_matrix__73__element_i, (IData)(0x00000020U));
                __Vtask_encode_bitsliced_matrix__73__bit_i 
                    = VL_MODDIVS_III(32, __Vtask_encode_bitsliced_matrix__73__element_i, (IData)(0x00000020U));
                __Vtask_encode_bitsliced_matrix__73__packed_bit 
                    = ((VL_MULS_III(32, (IData)(4U), 
                                    VL_MULS_III(32, __Vtask_encode_bitsliced_matrix__73__vector_i, __Vtask_encode_bitsliced_matrix__73__m)) 
                        + VL_MULS_III(32, (IData)(0x00000020U), __Vtask_encode_bitsliced_matrix__73__leg_i)) 
                       + __Vtask_encode_bitsliced_matrix__73__bit_i);
                __Vtask_encode_bitsliced_matrix__73__packed_data.atWrite(
                                                                         (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                          >> 3U)) 
                    = (0x000000ffU & (__Vtask_encode_bitsliced_matrix__73__packed_data.at(
                                                                                (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                                >> 3U)) 
                                      | VL_SHIFTL_III(8,32,32, 
                                                      (1U 
                                                       & __Vtask_encode_bitsliced_matrix__73__decoded.at(
                                                                                ((__Vtask_encode_bitsliced_matrix__73__vector_i 
                                                                                * __Vtask_encode_bitsliced_matrix__73__m) 
                                                                                + __Vtask_encode_bitsliced_matrix__73__element_i))), 
                                                      VL_MODDIVS_III(32, __Vtask_encode_bitsliced_matrix__73__packed_bit, (IData)(8U)))));
                __Vtask_encode_bitsliced_matrix__73__packed_bit 
                    = ((VL_MULS_III(32, (IData)(4U), 
                                    VL_MULS_III(32, __Vtask_encode_bitsliced_matrix__73__vector_i, __Vtask_encode_bitsliced_matrix__73__m)) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (__Vtask_encode_bitsliced_matrix__73__legs 
                                       + __Vtask_encode_bitsliced_matrix__73__leg_i))) 
                       + __Vtask_encode_bitsliced_matrix__73__bit_i);
                __Vtask_encode_bitsliced_matrix__73__packed_data.atWrite(
                                                                         (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                          >> 3U)) 
                    = (0x000000ffU & (__Vtask_encode_bitsliced_matrix__73__packed_data.at(
                                                                                (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                                >> 3U)) 
                                      | VL_SHIFTL_III(8,32,32, 
                                                      (1U 
                                                       & (__Vtask_encode_bitsliced_matrix__73__decoded.at(
                                                                                ((__Vtask_encode_bitsliced_matrix__73__vector_i 
                                                                                * __Vtask_encode_bitsliced_matrix__73__m) 
                                                                                + __Vtask_encode_bitsliced_matrix__73__element_i)) 
                                                          >> 1U)), 
                                                      VL_MODDIVS_III(32, __Vtask_encode_bitsliced_matrix__73__packed_bit, (IData)(8U)))));
                __Vtask_encode_bitsliced_matrix__73__packed_bit 
                    = ((VL_MULS_III(32, (IData)(4U), 
                                    VL_MULS_III(32, __Vtask_encode_bitsliced_matrix__73__vector_i, __Vtask_encode_bitsliced_matrix__73__m)) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (VL_MULS_III(32, (IData)(2U), __Vtask_encode_bitsliced_matrix__73__legs) 
                                       + __Vtask_encode_bitsliced_matrix__73__leg_i))) 
                       + __Vtask_encode_bitsliced_matrix__73__bit_i);
                __Vtask_encode_bitsliced_matrix__73__packed_data.atWrite(
                                                                         (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                          >> 3U)) 
                    = (0x000000ffU & (__Vtask_encode_bitsliced_matrix__73__packed_data.at(
                                                                                (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                                >> 3U)) 
                                      | VL_SHIFTL_III(8,32,32, 
                                                      (1U 
                                                       & (__Vtask_encode_bitsliced_matrix__73__decoded.at(
                                                                                ((__Vtask_encode_bitsliced_matrix__73__vector_i 
                                                                                * __Vtask_encode_bitsliced_matrix__73__m) 
                                                                                + __Vtask_encode_bitsliced_matrix__73__element_i)) 
                                                          >> 2U)), 
                                                      VL_MODDIVS_III(32, __Vtask_encode_bitsliced_matrix__73__packed_bit, (IData)(8U)))));
                __Vtask_encode_bitsliced_matrix__73__packed_bit 
                    = ((VL_MULS_III(32, (IData)(4U), 
                                    VL_MULS_III(32, __Vtask_encode_bitsliced_matrix__73__vector_i, __Vtask_encode_bitsliced_matrix__73__m)) 
                        + VL_MULS_III(32, (IData)(0x00000020U), 
                                      (VL_MULS_III(32, (IData)(3U), __Vtask_encode_bitsliced_matrix__73__legs) 
                                       + __Vtask_encode_bitsliced_matrix__73__leg_i))) 
                       + __Vtask_encode_bitsliced_matrix__73__bit_i);
                __Vtask_encode_bitsliced_matrix__73__packed_data.atWrite(
                                                                         (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                          >> 3U)) 
                    = (0x000000ffU & (__Vtask_encode_bitsliced_matrix__73__packed_data.at(
                                                                                (__Vtask_encode_bitsliced_matrix__73__packed_bit 
                                                                                >> 3U)) 
                                      | VL_SHIFTL_III(8,32,32, 
                                                      (1U 
                                                       & (__Vtask_encode_bitsliced_matrix__73__decoded.at(
                                                                                ((__Vtask_encode_bitsliced_matrix__73__vector_i 
                                                                                * __Vtask_encode_bitsliced_matrix__73__m) 
                                                                                + __Vtask_encode_bitsliced_matrix__73__element_i)) 
                                                          >> 3U)), 
                                                      VL_MODDIVS_III(32, __Vtask_encode_bitsliced_matrix__73__packed_bit, (IData)(8U)))));
                __Vtask_encode_bitsliced_matrix__73__element_i 
                    = ((IData)(1U) + __Vtask_encode_bitsliced_matrix__73__element_i);
            }
            __Vtask_encode_bitsliced_matrix__73__vector_i 
                = ((IData)(1U) + __Vtask_encode_bitsliced_matrix__73__vector_i);
        }
        __Vtask_mayo_keypair_from_seed__3__p3_packed 
            = __Vtask_encode_bitsliced_matrix__73__packed_data;
        __Vfunc_mayo_pk_bytes__74__p = vlSelfRef.__Vtask_mayo_keypair_from_seed__3__parameter_set;
        __Vfunc_mayo_pk_bytes__74__Vfuncout = 0U;
        __Vfunc_mayo_pk_bytes__74__Vfuncout = ((1U 
                                                == __Vfunc_mayo_pk_bytes__74__p)
                                                ? 0x00000490U
                                                : (
                                                   (2U 
                                                    == __Vfunc_mayo_pk_bytes__74__p)
                                                    ? 0x00001570U
                                                    : 
                                                   ((3U 
                                                     == __Vfunc_mayo_pk_bytes__74__p)
                                                     ? 0x00000a60U
                                                     : 
                                                    ((5U 
                                                      == __Vfunc_mayo_pk_bytes__74__p)
                                                      ? 0x00001390U
                                                      : 0U))));
        __Vtask_mayo_keypair_from_seed__3____VlefCall_8__mayo_pk_bytes 
            = __Vfunc_mayo_pk_bytes__74__Vfuncout;
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_pk.renew(__Vtask_mayo_keypair_from_seed__3____VlefCall_8__mayo_pk_bytes);
        __Vtask_mayo_keypair_from_seed__3__i = 0U;
        while (VL_LTS_III(32, __Vtask_mayo_keypair_from_seed__3__i, __Vtask_mayo_keypair_from_seed__3__pk_seed_bytes)) {
            vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_pk.atWrite(__Vtask_mayo_keypair_from_seed__3__i) 
                = __Vtask_mayo_keypair_from_seed__3__seed_pk.at(__Vtask_mayo_keypair_from_seed__3__i);
            __Vtask_mayo_keypair_from_seed__3__i = 
                ((IData)(1U) + __Vtask_mayo_keypair_from_seed__3__i);
        }
        __Vtask_mayo_keypair_from_seed__3__i = 0U;
        while (VL_LTS_III(32, __Vtask_mayo_keypair_from_seed__3__i, __Vtask_mayo_keypair_from_seed__3__p3_packed.size())) {
            vlSelfRef.__Vtask_mayo_keypair_from_seed__3__compact_pk.atWrite(
                                                                            (__Vtask_mayo_keypair_from_seed__3__pk_seed_bytes 
                                                                             + __Vtask_mayo_keypair_from_seed__3__i)) 
                = __Vtask_mayo_keypair_from_seed__3__p3_packed.at(__Vtask_mayo_keypair_from_seed__3__i);
            __Vtask_mayo_keypair_from_seed__3__i = 
                ((IData)(1U) + __Vtask_mayo_keypair_from_seed__3__i);
        }
        vlSelfRef.__Vtask_mayo_keypair_from_seed__3__ok = 1U;
        __Vlabel0: ;
    }
}
