#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeGetActionUnitResultTileCoordinatesArgumentFormatStorage[];
extern u8 *Battle_GetActionUnitEntryByIndex(s32, s32);
s32 BattleScriptNative_GetActionUnitResultTileCoordinates(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u8 *t = *(u8 **)(vmView + 0x2d0);
    s32 a;
    s32 *b, *c;
    u8 *r;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetActionUnitResultTileCoordinatesArgumentFormatStorage, &a, &b, &c);
    r = Battle_GetActionUnitEntryByIndex(*(s32 *)(t + 8), a);
    *b = r[0x174];
    *c = r[0x175];
    return 2;
}
