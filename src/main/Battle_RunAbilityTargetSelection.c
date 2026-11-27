#include "types.h"

extern void Map_SetTileHighlightDrawingEnabled(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Battle_RunAbilityDirectionSelection(u32 a, u8 *b, u32 c, void *d, u32 f, u32 g, u32 h);
extern u32 Ability_PrefersDirectionTargetSelection(u32 a);
extern u32 Ability_PrefersActorCenteredTargetSelection(u32 a);
extern u32 Ability_HasOperation0FWithTargetModeNineteen(u32 a);
extern u32 Ability_UsesTargetModeEighteen(u32 a);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern u8 *UnitActor_FindByUnit(u8 *a, u32 b);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 a, u8 *b, u32 c, void *d, u32 *e, u32 s, u32 f, u32 g, u32 h, u32 i, u32 j, u32 l, u32 k);
extern void MapCursor_SetModeForAbility(u32 a, u32 b, u32 c);
extern void Battle_SetUnitSelectionEnabled(u32 a);
extern void Task_WaitForInputOrTimeout(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 Battle_RunAbilityTargetTileSelection(u32 a, u8 *b, u32 c, void *d, u32 *e, u32 s, u32 t);
extern void UnitActor_ResetLinkedListColors(u8 *a);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 a, u32 b);
extern void Battle_RemoveFirstActionCommand(u8 *a);
extern void MapCursor_SetMode(u32 a);
extern void ScriptVm_PushArguments(u32 a, const char *b, u32 c);
extern void ScriptVm_CallFunction(u32 a, u32 b, u32 c);
extern const char gBattleAbilityTargetSelectionCompletionArgumentFormat[];

typedef struct { u32 w[4]; } S16;
typedef struct { u8 pad[0xc]; S16 s; } O;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*f)(u32); } *t; u32 w910; u8 pad2[0x18]; u32 w92c; } W;
typedef struct { u32 a; u32 b; u32 c; u32 d; } B;

u32 Battle_RunAbilityTargetSelection(O *a, u8 *b, u32 c, u32 d, S16 *e, u32 f, u32 g, u32 h)
{
    u32 r;
    s8 v1;
    s32 v2;
    u8 *p;
    B buf;

    a->s = *e;
    Map_SetTileHighlightDrawingEnabled(0);
    if (g != 0) {
        MI_CpuFill8(&buf, 0, 0x10);
        buf.a = 0x31f;
        buf.b = 0;
        r = Battle_RunAbilityDirectionSelection((u32)a, b, c, &buf, f, 1, h);
    } else if (d == 0 && Ability_PrefersDirectionTargetSelection((u16)e->w[0]) != 0) {
        r = Battle_RunAbilityDirectionSelection((u32)a, b, c, e, f, 0, h);
    } else if (d != 0 || Ability_PrefersActorCenteredTargetSelection((u16)e->w[0]) != 0 || (Ability_HasOperation0FWithTargetModeNineteen((u16)e->w[0]) != 0 && Battle_UsesAutomaticUnitCommandInput(c) != 0) || Ability_UsesTargetModeEighteen((u16)e->w[0]) != 0) {
        s16 sx;
        s16 sy;
        p = UnitActor_FindByUnit(b + 0x1b8 + 0x9c00, c);
        sx = *(s16 *)(p + 0x30);
        sy = *(s16 *)(p + 0x34);
        v1 = (s8)(sx / 32);
        v2 = (s8)(sy / 32);
        if (Ability_HasOperation0FWithTargetModeNineteen((u16)e->w[0]) != 0 && Battle_UsesAutomaticUnitCommandInput(h) != 0) {
            u8 *q = (u8 *)((W *)(b + 0xc000))->w92c;
            v1 = (s8)q[0x18];
            v2 = (s8)q[0x19];
        }
        r = Battle_RunAbilityTargetSelectionByType((u32)a, b, c, p, (u32 *)e, f, (u8)v1, (u8)v2, 0, 0, 0, d, h);
    } else {
        p = UnitActor_FindByUnit(b + 0x1b8 + 0x9c00, c);
        if (Battle_UsesAutomaticUnitCommandInput(h) == 0) {
            MapCursor_SetModeForAbility(h, (u16)e->w[0], 1);
            Battle_SetUnitSelectionEnabled(1);
            ((W *)(b + 0xc000))->t->f(1);
        } else {
            MapCursor_SetModeForAbility(h, (u16)e->w[0], 4);
            Battle_SetUnitSelectionEnabled(0);
            Task_WaitForInputOrTimeout(*(u32 *)(b + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
        }
        r = Battle_RunAbilityTargetTileSelection((u32)a, b, c, p, (u32 *)e, f, h);
    }
    UnitActor_ResetLinkedListColors(b + 0x1b8 + 0x9c00);
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    Battle_SetUnitWindowSelectionFromUnit(0, 1);
    if (Battle_UsesAutomaticUnitCommandInput(h) != 0) {
        Battle_RemoveFirstActionCommand(b);
        Task_WaitForInputOrTimeout(*(u32 *)(b + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
    } else {
        ((W *)(b + 0xc000))->t->f(1);
    }
    MapCursor_SetMode(0);
    Battle_SetUnitSelectionEnabled(0);
    ScriptVm_PushArguments(((W *)(b + 0xc000))->w910, gBattleAbilityTargetSelectionCompletionArgumentFormat, c);
    ScriptVm_CallFunction(((W *)(b + 0xc000))->w910, 5, 1);
    return r;
}
