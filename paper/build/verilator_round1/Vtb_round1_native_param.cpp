// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_round1_native_param__pch.h"

//============================================================
// Constructors

Vtb_round1_native_param::Vtb_round1_native_param(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_round1_native_param__Syms(contextp(), _vcname__, this)}
    , __PVT__mayo_crypto_pkg{vlSymsp->TOP.__PVT__mayo_crypto_pkg}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_round1_native_param::Vtb_round1_native_param(const char* _vcname__)
    : Vtb_round1_native_param(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_round1_native_param::~Vtb_round1_native_param() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_round1_native_param___024root___eval_debug_assertions(Vtb_round1_native_param___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_round1_native_param___024root___eval_static(Vtb_round1_native_param___024root* vlSelf);
void Vtb_round1_native_param___024root___eval_initial(Vtb_round1_native_param___024root* vlSelf);
void Vtb_round1_native_param___024root___eval_settle(Vtb_round1_native_param___024root* vlSelf);
void Vtb_round1_native_param___024root___eval(Vtb_round1_native_param___024root* vlSelf);

void Vtb_round1_native_param::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_round1_native_param::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_round1_native_param___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_round1_native_param___024root___eval_static(&(vlSymsp->TOP));
        Vtb_round1_native_param___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_round1_native_param___024root___eval_settle(&(vlSymsp->TOP));
        vlSymsp->__Vm_didInit = true;
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_round1_native_param___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_round1_native_param::eventsPending() { return false; }

uint64_t Vtb_round1_native_param::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vtb_round1_native_param::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_round1_native_param___024root___eval_final(Vtb_round1_native_param___024root* vlSelf);

VL_ATTR_COLD void Vtb_round1_native_param::final() {
    contextp()->executingFinal(true);
    Vtb_round1_native_param___024root___eval_final(&(vlSymsp->TOP));
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_round1_native_param::hierName() const { return vlSymsp->name(); }
const char* Vtb_round1_native_param::modelName() const { return "Vtb_round1_native_param"; }
unsigned Vtb_round1_native_param::threads() const { return 1; }
void Vtb_round1_native_param::prepareClone() const { contextp()->prepareClone(); }
void Vtb_round1_native_param::atClone() const {
    contextp()->threadPoolpOnClone();
}
