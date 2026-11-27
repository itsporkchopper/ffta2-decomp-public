#include "types.h"
typedef struct { u32 f0 : 1; } Fl;
typedef struct { u8 pad[0xc]; void (*fn)(u32); } F;
typedef struct { u8 pad[0x10]; u8 *p; } Q;
typedef struct { u8 pad[0x3c]; u16 f3c; u16 f3e; u16 f40; u8 pad2[0x32]; Q *f74; } O;
typedef struct { u8 pad[4]; s16 f4; s16 f6; s16 f8; u8 fb; u8 pad2[5]; } B;
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Battle_GetContext(void);
extern u8 UnitActor_GetDirection(O *);
extern u32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(u32);
extern u32 UnitActor_GetUnit(O *);
extern void Battle_SetUnitWindowSelectionFromUnit(u32, u32);
extern void Battle_MoveCameraToUnitAndWait(u32, u32, u32, F *);
extern BOOL Battle_UsesAutomaticUnitCommandInput(u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void UiTextPanel_SetNormalBrightnessById(u32, u32);
extern void BattleVisual_LoadDirectionCursorFrame(B *, F *);
extern void Task_WaitForInputOrTimeout(F *, u32, u32, u32, u32);
extern void UnitActor_GetTilePosition(O *, u8 *, u8 *);
extern u8 Battle_GetDirectionTowardNearestFilteredUnitOrRandom(u32, u32, u32);
extern u8 Battle_GetPreferredUnitFacingDirection(u32, u32, u32);
extern void Battle_RemoveFirstActionCommand(u8 *);
extern u32 Pad_GetPressed(void);
extern u32 Battle_ApplyDirectionTouchInput(u32, O *, u8 *, u8 *);
extern void *func_020a0c74(void);
extern void Sound_PlayMenuEffect(u32);
extern void UnitActor_QueueTurnByUnit(u32, u32, u32);
extern void UnitActor_QueueStateAnimationByUnit(u8 *, u32, u32);
extern BOOL UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern u8 *Unit_GetProperty(u32, u32);
extern void UiTextPanel_HideGroup(u32);
extern BOOL UnitActor_SwitchAnimation(u32, O *, u32, u32, u32, u32, u32);
extern void SpriteFrame_FreeRuntimeAndClear(B *);
extern void Unit_SaveBattleSlotDirection(u8 *);
u32 Battle_RunUnitDirectionSelection(u32 a, O *o, u32 c, u32 d, u32 e, F *f)
{
    u8 *G;
    u8 r6;
    u32 r4, r7, r8, v10, v18, v14;
    struct { u8 b1c; u8 b1d; u8 b1e; u8 b1f; u8 b20; u8 b21; u8 pad[2]; B b; } l;
    MI_CpuFill8(&l.b, 0, 0x10);
    G = Battle_GetContext();
    G[0xc93c] = (s8)G[0xc93c] + 1;
    r6 = UnitActor_GetDirection(o);
    if (o->f74 == 0) v10 = 1; else v10 = *(u16 *)(o->f74->p + 0x14a);
    v14 = MapCursor_GetMode();
    MapCursor_SetMode(0);
    if (e) Battle_SetUnitWindowSelectionFromUnit(UnitActor_GetUnit(o), 1);
    Battle_MoveCameraToUnitAndWait(a, UnitActor_GetUnit(o), c, f);
    if (!Battle_UsesAutomaticUnitCommandInput(UnitActor_GetUnit(o))) {
        UiTextPanel_Show(0, 3, 0x23de, 0);
        UiTextPanel_SetNormalBrightnessById(3, d);
    }
    f->fn(1);
    BattleVisual_LoadDirectionCursorFrame(&l.b, f);
    G = Battle_GetContext();
    *(B **)(G + 0xc920) = &l.b;
    l.b20 = r6;
    l.b21 = r6;
    l.b.fb = r6;
    {
        u16 x = o->f3c;
        u16 y = o->f3e;
        v18 = r6;
        l.b.f6 = y;
        l.b.f4 = x;
        l.b.f8 = o->f40;
        l.b.f6 = l.b.f6 - 0x20;
    }
    for (;;) {
        if (Battle_UsesAutomaticUnitCommandInput(UnitActor_GetUnit(o))) {
            r4 = 0;
            Task_WaitForInputOrTimeout(f, 4, 1, 0xa9, r4);
            r8 = 1;
            G = Battle_GetContext();
            l.b20 = *(u8 *)(*(u32 *)(G + 0xc92c) + 0x1a);
            if (l.b20 == 0xff) {
                UnitActor_GetTilePosition(o, &l.b1f, &l.b1e);
                l.b20 = Battle_GetDirectionTowardNearestFilteredUnitOrRandom(UnitActor_GetUnit(o), l.b1f, l.b1e);
            } else if (l.b20 == 0xfe) {
                UnitActor_GetTilePosition(o, &l.b1d, &l.b1c);
                l.b20 = Battle_GetPreferredUnitFacingDirection(UnitActor_GetUnit(o), l.b1d, l.b1c);
            }
            Battle_RemoveFirstActionCommand(Battle_GetContext());
        } else {
            r8 = Pad_GetPressed();
            if (!(r8 & 0xf0)) r7 = Battle_ApplyDirectionTouchInput(0, o, &l.b20, &l.b21);
            if (r7 != 0) { r8 = r7; goto dpad; }
        }
        if (!((Fl *)func_020a0c74())->f0) {
dpad:
            if (r8 & 0x20) l.b20 = 1;
            else if (r8 & 0x10) l.b20 = 2;
            else if (r8 & 0x40) l.b20 = 3;
            else if (r8 & 0x80) l.b20 = 0;
        } else {
            if (r8 & 0x20) l.b20 = 0;
            else if (r8 & 0x10) l.b20 = 3;
            else if (r8 & 0x40) l.b20 = 1;
            else if (r8 & 0x80) l.b20 = 2;
        }
        r4 = l.b20;
        l.b.fb = r4;
        if (r6 != r4) {
            r6 = r4;
            l.b21 = 0xff;
            Sound_PlayMenuEffect(6);
            UnitActor_QueueTurnByUnit(UnitActor_GetUnit(o), r4, 0);
            G = Battle_GetContext();
            UnitActor_QueueStateAnimationByUnit(G + 0x1b8 + 0x9c00, UnitActor_GetUnit(o), 0);
            r4 = 1;
            for (;;) {
                G = Battle_GetContext();
                if (UnitActor_IsQueueEmptyByUnit(G + 0x1b8 + 0x9c00, UnitActor_GetUnit(o))) break;
                f->fn(r4);
            }
        }
        if (r8 & 1) {
            if (Battle_UsesAutomaticUnitCommandInput(UnitActor_GetUnit(o))) f->fn(0x10);
            Unit_GetProperty(UnitActor_GetUnit(o), 1)[10] = l.b20;
            if (e) Battle_SetUnitWindowSelectionFromUnit(0, 1);
            UiTextPanel_HideGroup(0);
            Sound_PlayMenuEffect(1);
            r4 = 1;
            break;
        } else if (r8 & 2) {
            if (d == 0) {
                Sound_PlayMenuEffect(0xa);
            } else {
                r4 = 1;
                for (;;) {
                    if (UnitActor_SwitchAnimation(a, o, v10, v18, 0, 0, 0)) break;
                    f->fn(r4);
                }
                UiTextPanel_HideGroup(0);
                Sound_PlayMenuEffect(4);
                MapCursor_SetMode(v14);
                r4 = 0;
                break;
            }
        }
        f->fn(1);
    }
    G = Battle_GetContext();
    *(u32 *)(G + 0xc920) = 0;
    f->fn(1);
    SpriteFrame_FreeRuntimeAndClear(&l.b);
    G = Battle_GetContext();
    G[0xc93c] = (s8)G[0xc93c] - 1;
    if (r4) Unit_SaveBattleSlotDirection(Unit_GetProperty(UnitActor_GetUnit(o), 1));
    return r4;
}
