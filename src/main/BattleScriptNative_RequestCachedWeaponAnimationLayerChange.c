#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptNativeRequestCachedWeaponAnimationLayerChangeArgumentFormatStorage[];
typedef struct { u8 pad[8]; u16 h8; } Inf;
typedef struct { u8 pad[0xda]; u16 hda; } O;
extern void *Unit_GetNthWeapon(void *, s32);
extern Inf *ItemData_GetRecord(void *);
extern O *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_RequestCachedAnimationLayerChange(void *, O *, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActor_SetCachedAnimationLayerItemPaletteOffset(O *, u32, void *, s32, s32);
s32 BattleScriptNative_RequestCachedWeaponAnimationLayerChange(void *vm, u32 functionId)
{
    s32 a, b, c, d;
    void *r4;
    Inf *r6;
    O *r5;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeRequestCachedWeaponAnimationLayerChangeArgumentFormatStorage, &a, &b, &c, &d);
    r4 = Unit_GetNthWeapon((void *)a, 0);
    if (r4 != 0) {
        r6 = ItemData_GetRecord(r4);
        r5 = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
        UnitActor_RequestCachedAnimationLayerChange(Battle_GetContext() + 0x1b8 + 0x9c00, r5, 1, (u16)b, r6->h8, (u16)c, 0, d, 0);
        if (d != 0) {
            UnitActor_SetCachedAnimationLayerItemPaletteOffset(r5, (u16)b, r4, 1, 0);
            UnitActor_SetCachedAnimationLayerItemPaletteOffset(r5, (u16)b, r4, 1, 1);
        } else {
            UnitActor_SetCachedAnimationLayerItemPaletteOffset(r5, (u16)b, r4, 1, (r5->hda & 4) != 0);
        }
    }
    return 2;
}
