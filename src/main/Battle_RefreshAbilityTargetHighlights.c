#include "types.h"
extern u8 *AbilityData_GetRecord(s32 a);
extern void Map_ClearAllTileHighlightCodes(void);
extern void UnitActor_ResetLinkedListColors(void *a);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 a);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 a);
extern s32 Ability_HasOperation0FWithTargetModeNineteen(s32 a);
extern s32 Battle_BuildAbilityTileList(void *buf, s32 a, s32 b, s32 c, s32 d, u8 e, u8 f, s8 g, s8 h);
extern void *Mem_AllocHeap5(s32 n);
extern s32 Battle_GetUnitTileHighlightCode(s32 a);
extern void Map_SetTileHighlightCode(u32 a, u32 b, u32 c);
extern void Battle_DimInvalidAbilityTargetActors(void *buf, s32 n, s32 a, s32 b, void *g);
extern void Mem_Free(void *p);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
extern void Map_SetTileHighlightDrawingEnabled(s32 a);
s32 Battle_RefreshAbilityTargetHighlights(u8 *g0, s32 a0, s32 b0, s32 c0, u8 e, u8 f, s8 h, s8 k, s32 d)
{
    s32 a = a0;
    u8 *g = g0;
    u8 *info;
    s32 dd;
    s32 n;
    s32 c = c0;
    s32 b = b0;
    s32 i;
    u8 *buf;
    info = AbilityData_GetRecord(c);
    Map_ClearAllTileHighlightCodes();
    UnitActor_ResetLinkedListColors(g + 0x1b8 + 0x9c00);
    if (Ability_UsesMapObjectPlacementTargeting(c) != 0) {
        if (Battle_UsesAutomaticUnitCommandInput(a) != 0) return 1;
    }
    if (info[0xb] == 5) return 1;
    if (info[0xb] == 0x12) return 1;
    if (Ability_HasOperation0FWithTargetModeNineteen(c) != 0) {
        if (Battle_UsesAutomaticUnitCommandInput(a) != 0) return 1;
    }
    dd = d;
    n = Battle_BuildAbilityTileList(0, a, b, c, dd, e, f, h, k);
    if (n == 0) return 1;
    buf = Mem_AllocHeap5(n * 2);
    Battle_BuildAbilityTileList(buf, a, b, c, dd, e, f, h, k);
    i = 0;
    goto cond;
body:
    Map_SetTileHighlightCode(buf[i * 2], buf[i * 2 + 1], Battle_GetUnitTileHighlightCode(a) & 0xff);
    i++;
cond:
    if (i < n) goto body;
    Battle_DimInvalidAbilityTargetActors(buf, n, c, a, g);
    Mem_Free(buf);
    Map_SetTileHighlightDrawingEnabled(1);
    return 1;
}
