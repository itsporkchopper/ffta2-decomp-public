#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
typedef struct { u32 f0, f4, f8, fc; } L;
typedef struct { u8 pad[0x30]; s16 f30; u16 pad2; s16 f34; } H;
typedef struct { u32 f0, f4; u8 pad[8]; u32 k : 6; u32 x : 1; u32 flag : 1; } E;
typedef struct { u8 pad[0x10]; u32 f10; u16 f14; u16 f16; u8 pad2[4]; u32 f1c; u8 f20; } Q;
extern u8 *Battle_GetContext(void);
extern H *UnitActor_FindByUnit(void *p, s32 id);
extern void MapCursor_SetTilePosition(u8 a, u8 b);
extern void MapCursor_SetMode(s32 a);
extern u32 Unit_GetProperty(s32 a, s32 b);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(u32 a);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 a, s32 b);
extern void Battle_EnableCursorHeightWindow(void);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 a);
extern void Battle_SetUnitSelectionEnabled(s32 a);
extern void Battle_InitializeUnitAiRuntime(s32 a, M *m, u32 f);
extern s32 Battle_IsUnitAiScriptWorkerPending(void);
extern void Battle_ReleaseUnitAiRuntime(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void BattleMenu_SetChoiceResult(void *p);
extern void BattleMenu_CreateChoiceHost(void *p);
extern u32 Battle_RunUnitCommandSelection(E *e, L *d, M *m);
u32 Battle_SelectUnitCommand(u8 *a, s32 b, u32 c, L *d, E *e)
{
    H *h = UnitActor_FindByUnit(a + 0x9db8, b);
    s32 x = h->f34;
    s32 y = h->f30;
    Q *q;
    MapCursor_SetTilePosition(y / 32, x / 32);
    MapCursor_SetMode(4);
    e->f0 = Unit_GetProperty(b, 1);
    e->f4 = c;
    e->flag = (c & 0x10) != 0;
    Battle_RequestFirstCachedOrderUnitPreviewAndWait(*(u32 *)(a + 0xc90c));
    Battle_SetUnitWindowSelectionFromUnit(b, 0);
    Battle_EnableCursorHeightWindow();
    if (Battle_UsesAutomaticUnitCommandInput(b) != 0) {
        Battle_SetUnitSelectionEnabled(0);
        if (*(u32 *)(a + 0xc92c) == 0) {
            u32 f = 0;
            if (c & 1) f |= 1;
            if (c & 2) f |= 2;
            f |= 4;
            Battle_InitializeUnitAiRuntime(b, *(M **)(a + 0xc90c), f);
            for (;;) {
                if (Battle_IsUnitAiScriptWorkerPending() == 0) break;
                (*(M **)(a + 0xc90c))->cb(1);
            }
            Battle_ReleaseUnitAiRuntime();
        }
        q = *(Q **)(a + 0xc92c);
        if (q != 0) {
            L l;
            MI_CpuFill8(&l, 0, 0x10);
            switch (q->f10) {
            case 0:
                l.f0 = 0x10000004;
                *d = l;
                BattleMenu_SetChoiceResult(&l);
            break;
            case 0x80000000:
                l.f0 = q->f16;
                l.f4 = q->f14;
                *(u8 *)&l.f8 = q->f20;
                l.fc = q->f1c;
                *d = l;
                BattleMenu_SetChoiceResult(&l);
            }
        return q->f10;
        }
    } else {
        Battle_SetUnitSelectionEnabled((c & 8) != 0);
        *(u32 *)(Battle_GetContext() + 0xc930) &= ~1;
        BattleMenu_CreateChoiceHost(e);
        switch (Battle_RunUnitCommandSelection(e, d, *(M **)(a + 0xc90c)) - 0x10000001) {
        case 4:
            Battle_SetUnitWindowSelectionFromUnit(0, 0);
            return d->f4 | 0x8000000;
        case 5:
            Battle_SetUnitWindowSelectionFromUnit(0, 0);
            return 0x10000000;
        case 1:
            Battle_SetUnitSelectionEnabled(1);
            *(u32 *)(a + 0xc930) |= 0x10;
        case 0:
            return 0x20000000;
        case 2:
            return 0x40000000;
        case 3:
            return 0;
        case 6:
            return 0x4000000;
        default:
            return 0x80000000;
        }
    }
    return 0;
}
