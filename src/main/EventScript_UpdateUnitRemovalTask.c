#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"
typedef struct {
    u8 pad[8]; u8 *f8; u8 pad2; u8 fd; u8 pad3[2];
    u32 f10; u32 f14; u8 pad4[4]; u32 f1c;
    s16 e0; u8 e0pad[0x14];
    s16 e1; u8 e1pad[0x14];
    u8 f4c, f4d, f4e, f4f;
} O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern u32 EventScript_QueueUnitAnimation(u8 *h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 EventScript_QueueUnitTurn(u8 *h, u32 a);
extern u32 Efx_RequestUnitTransitionResource();
extern s32 Efx_GetHandleStatus(u32 a);
extern s32 Efx_IsHandleSequenceActive(u32 a, u32 b);
extern u32 Unit_GetProperty(u8 *h, u32 a);
extern void EfxPool_CreateInstanceWithInitialData(u32 a, void *b, u32 c);
extern void EfxPool_StartSequenceThunk(u32 a, u32 b);
extern void EventScript_SetUnitOpacityEnabled(u8 *h, u32 a, u32 b);
extern void *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *a, u32 b);
extern s32 EventScript_GetUnitAppearanceValue(u8 *h, u32 a);
extern void LineStepper_Init(void *p, s32 a, s32 b, s32 c, s32 d);
extern void LineStepper_Step(void *p);
extern s32 LineStepper_IsDone(void *p);
extern void UnitActor_GetWorldPositionByUnit(u8 *h, s16 *a, s16 *b, s16 *c);
extern void UnitActor_SetWorldPositionByUnit(u8 *h, s32 a, s32 b, s32 c);
extern void EventScript_SetUnitAppearance(u8 *h, u32 a, u32 b);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void BitArray_Set(u32 a, u32 b, u32 c);
extern void Battle_RebuildUnitOrderByMode(u32 a);
extern void MenuGraphics_StartUnitStripUnitListTransition(void *a, u32 b, u32 c);
extern u32 Unit_GetBattleSlotProperty(u8 *h, u32 a);
extern void SaveData_SetByteVariable(u32 a, u32 b);
extern s32 Unit_TestFlagSafe(u8 *h, u32 a);
extern void Unit_RemoveFromBattleWithActor(u8 *h);
extern void EventScript_FinalizeTaskContext(S *s);
static inline u32 chk(u8 *h, u32 m) { return (Unit_GetProperty(h, 8) & m) != 0; }
void EventScript_UpdateUnitRemovalTask(S *s)
{
    O *o = s->o;
    u8 *h;
    s32 p, q;
    u32 f, t, k;
    struct { u8 c; u8 pad; s16 z; s16 y; s16 x; } L;
    if (o == 0) return;
    switch (o->fd) {
    case 0:
        h = o->f8;
        if (o->f4f != 0) {
            o->f10 = EventScript_QueueUnitAnimation(h, 0, o->f4c, 0, 0, 0);
            o->fd = 4;
            o->f4e = 1;
            return;
        }
        o->f10 = EventScript_QueueUnitTurn(h, o->f4c);
        if (o->f10 == 0) {
            if (o->f4d == 0) { o->fd = 9; return; }
            o->fd = 6;
            return;
        }
        o->fd = 4;
        o->f4e = 6;
        break;
    case 1:
        o->f1c = Efx_RequestUnitTransitionResource();
        o->fd = 2;
        break;
    case 2: {
        if (Efx_GetHandleStatus(o->f1c) != 2) return;
        L.c = Unit_GetProperty(o->f8, 2);
        EfxPool_CreateInstanceWithInitialData(o->f1c, &L.c, 1);
        EfxPool_StartSequenceThunk(o->f1c, 3);
        o->fd = 3;
        break;
    }
    case 3: {
        h = o->f8;
        if (Efx_IsHandleSequenceActive(o->f1c, 3) != 0) return;
        EventScript_SetUnitOpacityEnabled(h, 0, 0);
        o->fd = 9;
        break;
    }
    case 4: {
        u32 r = o->f10;
        if (r == 0) {
            o->fd = o->f4e;
            return;
        }
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, r) == 0) return;
        o->f10 = 0;
        o->fd = o->f4e;
        break;
    }
    case 6:
        h = o->f8;
        o->f10 = EventScript_QueueUnitAnimation(h, 1, o->f4c, 1, 0, 0);
        o->fd = 4;
        o->f4e = 5;
        break;
    case 5: {
        h = o->f8;
        LineStepper_Init(&o->e1, EventScript_GetUnitAppearanceValue(h, 0), 0, 0, 0x10);
        p = 0;
        q = 0;
        UnitActor_GetWorldPositionByUnit(h, &L.x, &L.y, &L.z);
        switch (o->f4c) {
        case 0: p = L.z; q = (s16)(p + o->f4d); break;
        case 2: p = L.x; q = (s16)(p + o->f4d); break;
        case 3: p = L.z; q = (s16)(p - o->f4d); break;
        case 1: p = L.x; q = (s16)(p - o->f4d); break;
        }
        LineStepper_Init(&o->e0, p, 0, q, 0x10);
        o->fd = 7;
        break;
    }
    case 7: {
        h = o->f8;
        LineStepper_Step(&o->e1);
        EventScript_SetUnitAppearance(h, 0, o->e1 & 0xff);
        LineStepper_Step(&o->e0);
        UnitActor_GetWorldPositionByUnit(h, &L.x, &L.y, &L.z);
        switch (o->f4c) {
        case 0: L.z = o->e0; break;
        case 2: L.x = o->e0; break;
        case 3: L.z = o->e0; break;
        case 1: L.x = o->e0; break;
        }
        UnitActor_SetWorldPositionByUnit(h, L.x, L.y, L.z);
        if (LineStepper_IsDone(&o->e1) == 0) return;
        if (LineStepper_IsDone(&o->e0) != 0) o->fd = 9;
        break;
    }
    case 9: {
        h = o->f8;
        f = 1;
        if (Battle_AreResourceAndActorQueuesEmpty() == 0) return;
        t = (Unit_GetProperty(h, 8) & 0x40) ? f : 0;
        if (t != 0) f = 0;
        if (f != 0 && MenuGraphics_GetUnitStripState() == 1) {
            BitArray_Set(Unit_GetProperty(h, 0x27), 1, 1);
            Battle_RebuildUnitOrderByMode(0);
            o->f14 = (u32)h;
            if (chk(h, 0x800)) MenuGraphics_StartUnitStripUnitListTransition(&o->f14, 1, 0);
            else MenuGraphics_StartUnitStripUnitListTransition(&o->f14, 1, 1);
            o->fd = 8;
        } else {
            o->fd = 10;
        }
        break;
    }
    case 8:
        if (MenuGraphics_GetUnitStripState() == 1) o->fd = 10;
        break;
    case 10: {
        h = o->f8;
        k = 0;
        if (chk(h, 0x800)) {
            if (h[4] != 0) {
                u16 id = h[4] + 0x194;
                SaveData_SetByteVariable(id, Unit_GetBattleSlotProperty(h, 0x3b) & 0xff);
            }
            if (Unit_TestFlagSafe(h, 1) != 0) {
                BitArray_Set(Unit_GetProperty(h, 0x27), 1, 0);
                k = 1;
            }
        }
        Unit_RemoveFromBattleWithActor(h);
        if (k != 0) BitArray_Set(Unit_GetProperty(h, 0x27), 1, 1);
        EventScript_FinalizeTaskContext(s);
        break;
    }
    }
}
