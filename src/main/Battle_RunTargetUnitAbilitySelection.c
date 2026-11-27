#include "types.h"

extern u32 MapCursor_GetMode(void);
extern void UnitActor_ResetLinkedListColors(u8 *a);
extern u32 UnitActor_FindUnitAtTile(u8 *a, u8 b, u8 c);
extern void Map_ClearAllTileHighlightCodes(void);
extern void MapCursor_SetModeForAbility(u32 a, u32 b, u32 c);
extern void MapCursor_SetTilePosition(u8 a, u8 b);
extern void Battle_SetUnitSelectionEnabled(u32 a);
extern void UnitActor_GetRenderPositionByUnit(u32 a, s16 *b);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, s32 c);
extern s32 Battle_GetCameraMoveState(void);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 a, u32 b);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern void BattleMenu_CreateChoiceHost(void *a);
extern void Battle_RunUnitCommandSelection(void *a, void *b, u32 c);
extern void Battle_RemoveFirstActionCommand(u8 *a);
extern void *Mem_AllocHeap5(u32 a);
extern s32 Unit_BuildUsableAbilityRows(u32 a, void *b, u32 c);
extern void Mem_Free(void *a);
extern u32 Battle_RunAbilityTargetSelection(u32 a, u8 *b, u32 c, u32 d, void *e, void *f, u32 g, u32 h);

#pragma opt_strength_reduction off

typedef struct { u32 w[4]; u32 lo : 6; u32 mid : 26; } S;
typedef struct { u32 a; u32 b; u8 c; u8 pad[3]; u32 d; } B;
typedef struct { u16 id; u16 v; u32 pad; } Ent;
typedef struct { u8 pad[0x14]; u16 h14; u16 h16; u8 pad2[8]; u8 b20; u8 pad3[3]; } T;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*f)(u32); } *t; u8 pad2[0x1c]; T *q; } W;

static inline s32 nz(u32 v){ switch (v) { default: return 1; case 0x10000001: return 0; } }

u32 Battle_RunTargetUnitAbilitySelection(u32 *a, u8 *b, u32 c, u32 z, u32 *d, S *src, u8 m, u8 n)
{
    u32 v;
    u32 tk;
    u32 r6;
    S s;
    B buf;
    s16 pos[3];
    Ent *q;
    s32 i;
    s32 cnt;
    T *t;

    tk = MapCursor_GetMode();
    UnitActor_ResetLinkedListColors(b + 0x1b8 + 0x9c00);
    r6 = UnitActor_FindUnitAtTile(b + 0x1b8 + 0x9c00, m, n);
    if (r6 == 0) return 0;
    for (;;) {
        Map_ClearAllTileHighlightCodes();
        MapCursor_SetModeForAbility(c, (u16)*d, 4);
        MapCursor_SetTilePosition(m, n);
        Battle_SetUnitSelectionEnabled(0);
        UnitActor_GetRenderPositionByUnit(r6, pos);
        Battle_StartFourPointCameraMove(pos[0] - 0x80, pos[1] - 0x78, 0x10);
        goto cond;
body:
        ((W *)(b + 0xc000))->t->f(1);
cond:
        if (Battle_GetCameraMoveState() != 0) goto body;
        s = *src;
        s.w[2] = r6;
        s.lo = 0xc;
        Battle_SetUnitWindowSelectionFromUnit(r6, 1);
        MI_CpuFill8(&buf, 0, 0x10);
        if (Battle_UsesAutomaticUnitCommandInput(c) == 0) {
            BattleMenu_CreateChoiceHost(&s);
            Battle_RunUnitCommandSelection(&s, &buf, *(u32 *)(b + 0xc000 + 0x90c));
            if (!nz(buf.a)) {
                MapCursor_SetModeForAbility(c, (u16)*d, tk);
                Battle_SetUnitSelectionEnabled(1);
                return 0;
            }
        } else {
            Battle_RemoveFirstActionCommand(b);
            t = ((W *)(b + 0xc000))->q;
            buf.a = t->h16;
            buf.b = t->h14;
            buf.c = t->b20;
            buf.d = *(u32 *)((u8 *)t + 0x1c);
            q = Mem_AllocHeap5(0x400);
            cnt = Unit_BuildUsableAbilityRows(0x20, q, r6);
            i = 0;
            v = buf.a;
            goto lc;
lb:
            if (v == q[i].id) {
                buf.b = q[i].v;
                goto ld;
            }
            i++;
lc:
            if (i < cnt) goto lb;
ld:
            Mem_Free(q);
        }
        if (Battle_RunAbilityTargetSelection((u32)a, b, r6, 0, &buf, &s, 0, c) != 0) {
            a[2] = r6;
            return 1;
        }
    }
}
