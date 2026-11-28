#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptMoveCameraToWorldPositionArgumentFormat[];
extern s32 Map_GetSurfaceHeightAtWorldPosition(s16, s16);
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s16, s16, s16);
extern void Battle_StartThreePointCameraMove(s32, s32, s32);
extern void Battle_StartFourPointCameraMove(s32, s32, s32);
s32 BattleScriptNative_MoveCameraToWorldPosition(void *vm, u32 functionId)
{
    s32 worldX, worldHeight, worldZ, stepCount, curveMode;
    s16 projectedX, projectedY, projectedZ;
    ScriptVm_ReadArguments(vm, gBattleScriptMoveCameraToWorldPositionArgumentFormat, &worldX, &worldHeight, &worldZ, &stepCount, &curveMode);
    if (worldHeight < 0) worldHeight = Map_GetSurfaceHeightAtWorldPosition(worldX, worldZ);
    Map_ProjectWorldPosition(&projectedX, &projectedY, &projectedZ, worldX, worldHeight, worldZ);
    switch (curveMode) {
    case 0: Battle_StartThreePointCameraMove(projectedX - 0x80, projectedY - 0x78, stepCount); break;
    case 1: Battle_StartFourPointCameraMove(projectedX - 0x80, projectedY - 0x78, stepCount); break;
    }
    return 2;
}
