#include "battle_context.h"
typedef struct { u32 f0, f4, f8; u8 pad[0x1c]; u32 f28 : 4; } R;
typedef struct {
    u8 pad[0x3c]; R *effectResults; s16 effectResultCount; u16 effectResultMask; u16 flags; u8 pad2; s8 abilityEffectIndex;
    u8 pad3[0x18]; u32 stateSlots[8]; u32 selectionArgument; u32 nativeState4;
} BattleCalcRuntimeView;
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern u32 Battle_NextRandomU16(void);
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *vmContext, u32 operationCode);
extern const char gBattleCalcSetNativeStateArgumentFormat[], gBattleCalcGetNativeStateArgumentFormat[];
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 BattleCalc_DispatchNative(void *vmContext, u32 msg)
{
    ScriptVm *vm = vmContext;
    BattleCalcRuntimeView *calcRuntime = vm->clientContext;
    s32 setStateSelector, b11, slotIndex, d11, value;
    s32 getStateSelector, b12, c12, d12;
    switch (msg) {
    case 4:
        vm->intResult = Battle_NextRandomU16();
        return 2;
    case 0x11:
        ScriptVm_ReadArguments(vm, gBattleCalcSetNativeStateArgumentFormat, &setStateSelector, &b11, &slotIndex, &d11, &value);
        switch (setStateSelector) {
        case 0:
            if (slotIndex >= 0 && (u32)slotIndex < 8) calcRuntime->stateSlots[slotIndex] = value;
            break;
        case 4:
            calcRuntime->nativeState4 = value;
            break;
        }
        return 2;
    case 0x12:
        ScriptVm_ReadArguments(vm, gBattleCalcGetNativeStateArgumentFormat, &getStateSelector, &b12, &c12, &d12);
        switch (getStateSelector) {
        case 0:
            if (c12 >= 0 && (u32)c12 < 8) vm->intResult = calcRuntime->stateSlots[c12];
            else vm->intResult = 0;
            break;
        case 1:
            vm->intResult = calcRuntime->abilityEffectIndex;
            break;
        case 2: {
            s32 effectIndex = calcRuntime->abilityEffectIndex;
            if (effectIndex <= 0) {
                vm->intResult = 1;
            } else {
                s32 one = 1;
                s32 v = one;
                if ((calcRuntime->effectResultMask & (one << (effectIndex - 1))) == 0) v = 0;
                vm->intResult = (s8)v;
            }
            break;
        }
        case 3: {
            s32 i = 0;
            s32 p;
            vm->intResult = 0;
            goto cond;
        body: {
                R *r = (R *)((u8 *)calcRuntime->effectResults + i * 0x2c);
                if (r->f28 == c12) {
                    switch (b12) {
                    case 1: vm->intResult = r->f0; break;
                    case 2: vm->intResult = r->f4; break;
                    case 3: vm->intResult = r->f8; break;
                    }
                    break;
                }
            }
            i++;
        cond:
            if (i <= ((volatile BattleCalcRuntimeView *)calcRuntime)->effectResultCount) goto body;
            p = 0;
            goto fin;
        }
        fin:
            break;
        case 4:
            vm->intResult = calcRuntime->selectionArgument;
            break;
        case 5:
            if (b12 == 0) {
                vm->intResult = calcRuntime->flags & (1 << c12);
            } else {
                vm->intResult = (Battle_GetContext()->battleFlags & 0x20000000) != 0;
            }
            break;
        }
        return 2;
    default:
        return ScriptBuiltin_DispatchGameDataOperations(vmContext, msg);
    }
}
