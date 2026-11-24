#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de04[];
extern void BattleScript_GetUnitListMeanProjectedPosition(void *, s32, s32 *, s32 *);
extern void Battle_StartThreePointCameraMove(s32, s32, s32);
extern void Battle_StartFourPointCameraMove(s32, s32, s32);
typedef struct T { u8 pad[0x114]; u16 h114; u8 pad2[0xe]; void *f124; } T;
s32 BattleScriptNative_MoveCameraToUnitList(u8 *s)
{
    T *t = *(T **)(s + 0x2d0);
    s32 a, mode, x, y;
    ScriptVm_ReadArguments(s, data_0211de04, &a, &mode);
    BattleScript_GetUnitListMeanProjectedPosition(t->f124, t->h114, &x, &y);
    switch (mode) {
    case 0: Battle_StartThreePointCameraMove(x - 0x80, y - 0x78, a); break;
    case 1: Battle_StartFourPointCameraMove(x - 0x80, y - 0x78, a); break;
    }
    return 2;
}
