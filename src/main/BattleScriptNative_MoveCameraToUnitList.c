#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeMoveCameraToUnitListArgumentFormat[];
extern void BattleScript_GetUnitListMeanProjectedPosition(void *, s32, s32 *, s32 *);
extern void Battle_StartThreePointCameraMove(s32, s32, s32);
extern void Battle_StartFourPointCameraMove(s32, s32, s32);
typedef struct T { u8 pad[0x114]; u16 unitCount; u8 pad2[0xe]; void *units; } T;
s32 BattleScriptNative_MoveCameraToUnitList(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    T *context = *(T **)(vmView + 0x2d0);
    s32 stepCount, curveMode, meanProjectedX, meanProjectedY;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeMoveCameraToUnitListArgumentFormat, &stepCount, &curveMode);
    BattleScript_GetUnitListMeanProjectedPosition(context->units, context->unitCount, &meanProjectedX, &meanProjectedY);
    switch (curveMode) {
    case 0: Battle_StartThreePointCameraMove(meanProjectedX - 0x80, meanProjectedY - 0x78, stepCount); break;
    case 1: Battle_StartFourPointCameraMove(meanProjectedX - 0x80, meanProjectedY - 0x78, stepCount); break;
    }
    return 2;
}
