#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u8 pad[8]; u8 *f8; u8 pad2; u8 fd; u8 pad3[2];
    s16 e1; u8 e1pad[0x2a];
    u32 f3c; u32 f40;
    u8 f44, f45, f46, f47, f48, f49, f4a, f4b, f4c, f4d, f4e, f4f;
} O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern s32 Battle_HasUnitPlacementCapacity(s32 a);
extern u8 *Unit_FindOrCreateFromEventTemplate(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void Unit_AssignUnusedSelector(u32 a, u32 b);
extern u32 Unit_GetProperty(u8 *h, u32 a);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
extern u32 Map_GetTileHeight(u32 a, u32 b);
extern void Map_ProjectTilePosition(s16 *a, s16 *b, s16 *c, u32 d, u32 e, u32 f);
extern s32 EventScript_MoveMapView(s32 a, s32 b, u32 c, u32 d);
extern s32 EventScript_IsMapViewMoveDone(void);
extern u32 Efx_RequestUnitTransitionResource();
extern s32 Efx_GetHandleStatus(u32 a);
extern s32 Efx_IsHandleSequenceActive(u32 a, u32 b);
extern void EfxPool_CreateInstanceWithInitialData(u32 a, void *b, u32 c);
extern void EfxPool_StartSequenceThunk(u32 a, u32 b);
extern void EventScript_SetUnitOpacityEnabled(u8 *h, u32 a, u32 b);
extern void LineStepper_Init(void *p, s32 a, s32 b, s32 c, s32 d);
extern void LineStepper_Step(void *p);
extern s32 LineStepper_IsDone(void *p);
extern void EventScript_SetUnitAppearance(u8 *h, u32 a, u32 b);
extern void UnitActor_GetWorldPositionByUnit(u8 *h, s16 *a, s16 *b, s16 *c);
extern void UnitActor_SetWorldPositionByUnit(u8 *h, s32 a, s32 b, s32 c);
extern u32 EventAudio_GetPlayer(u32 a);
extern void SndPlayer_Start(u32 a, u32 b);
extern u32 EventScript_QueueUnitStateAnimation(u8 *h, u32 a);
extern void *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *a, u32 b);
extern void EventScript_SyncUnitActorDirectionAndPlacement(u8 *h);
extern s32 SaveData_GetFlag(u32 a);
extern void Battle_SetUnitReadinessToOneHundred(u8 *h);
extern u32 SaveData_GetByteVariable(u32 a);
extern void Battle_SetUnitAiProgramOverride(u8 *h, u32 a, u32 b);
extern s32 MenuGraphics_AppendUnitResourceLoad(u8 *h);
extern void Unit_AssignNumber(u8 *h);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void EventScript_FinalizeTaskContext(S *s);
static inline u32 chk(u8 *h, u32 m) { return (Unit_GetProperty(h, 8) & m) != 0; }
void EventScript_UpdateUnitEntranceTask(S *s)
{
    O *o = s->o;
    u8 *h;
    u32 f, g, t;
    struct { u8 c; u8 pad; s16 z; s16 y; s16 x; } L;
    if (o == 0) return;
    switch (o->fd) {
    case 0:
        if (Battle_HasUnitPlacementCapacity(-1) == 0) {
            o->fd = 14;
            return;
        }
        h = Unit_FindOrCreateFromEventTemplate(o->f45, 0x40, o->f46, o->f47, o->f48);
        if (o->f44 != 0) Unit_AssignUnusedSelector(o->f44, (Unit_GetProperty(h, 2) + 0x7f) & 0xff);
        o->f8 = h;
        o->fd = 1;
        break;
    case 1:
        if (Battle_AreResourceAndActorQueuesEmpty() == 0) return;
        if (o->f4c != 0) {
            u32 q = o->f47;
            u32 w = Map_GetTileHeight(o->f46, q);
            Map_ProjectTilePosition(&L.x, &L.y, &L.z, o->f46, w, q);
            L.x -= 0x80;
            L.y -= 0x74;
            if (EventScript_MoveMapView(L.x, L.y, 1, 0xc) != 0x10) o->fd = 2; else o->fd = 4;
        } else {
            o->fd = 4;
        }
        break;
    case 2:
        if (EventScript_IsMapViewMoveDone() == 0) return;
        o->f4e = 0;
        o->fd = 3;
        break;
    case 3: {
        u32 b = o->f4e;
        o->f4e = b + 1;
        if (b > 0x20) o->fd = 4;
        break;
    }
    case 4:
        if (o->f4b != 0) o->fd = 5; else o->fd = 8;
        break;
    case 5:
        o->f40 = Efx_RequestUnitTransitionResource();
        o->fd = 6;
        break;
    case 6:
        if (Efx_GetHandleStatus(o->f40) != 2) return;
        L.c = Unit_GetProperty(o->f8, 2);
        EfxPool_CreateInstanceWithInitialData(o->f40, &L.c, 1);
        EfxPool_StartSequenceThunk(o->f40, 2);
        o->fd = 7;
        break;
    case 7:
        h = o->f8;
        if (Efx_IsHandleSequenceActive(o->f40, 2) != 0) return;
        EventScript_SetUnitOpacityEnabled(h, 1, 0);
        o->fd = 10;
        break;
    case 8: {
        s32 a, b;
        h = o->f8;
        LineStepper_Init((u8 *)o + 0x26, 0, 0, 0x1f, 0x10);
        EventScript_SetUnitAppearance(h, 0, 0);
        UnitActor_GetWorldPositionByUnit(h, &L.x, &L.y, &L.z);
        a = 0;
        b = 0;
        switch (o->f48) {
        case 0: b = L.z; L.z = b - o->f49; a = L.z; break;
        case 2: b = L.x; L.x = b - o->f49; a = L.x; break;
        case 3: b = L.z; L.z = b + o->f49; a = L.z; break;
        case 1: b = L.x; L.x = b + o->f49; a = L.x; break;
        }
        LineStepper_Init((u8 *)o + 0x10, a, 0, b, 0x10);
        UnitActor_SetWorldPositionByUnit(h, L.x, L.y, L.z);
        EventScript_SetUnitOpacityEnabled(h, 1, 0);
        if (o->f4d != 0) {
            u32 v = EventAudio_GetPlayer(1);
            if (v != 0) SndPlayer_Start(v, o->f4d & 0x7f);
        }
        o->fd = 9;
        break;
    }
    case 9:
        h = o->f8;
        LineStepper_Step((u8 *)o + 0x26);
        EventScript_SetUnitAppearance(h, 0, *(s16 *)((u8 *)o + 0x26) & 0xff);
        LineStepper_Step((u8 *)o + 0x10);
        UnitActor_GetWorldPositionByUnit(h, &L.x, &L.y, &L.z);
        switch (o->f48) {
        case 0: L.z = *(s16 *)((u8 *)o + 0x10); break;
        case 2: L.x = *(s16 *)((u8 *)o + 0x10); break;
        case 3: L.z = *(s16 *)((u8 *)o + 0x10); break;
        case 1: L.x = *(s16 *)((u8 *)o + 0x10); break;
        }
        UnitActor_SetWorldPositionByUnit(h, L.x, L.y, L.z);
        if (LineStepper_IsDone((u8 *)o + 0x26) == 0) return;
        if (LineStepper_IsDone((u8 *)o + 0x10) != 0) o->fd = 10;
        break;
    case 10:
        o->f3c = EventScript_QueueUnitStateAnimation(o->f8, 1);
        o->f4f = 0xc;
        o->fd = 11;
        break;
    case 11: {
        u32 r = o->f3c;
        if (r == 0) {
            o->fd = o->f4f;
            return;
        }
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, r) == 0) return;
        o->f3c = 0;
        o->fd = o->f4f;
        break;
    }
    case 12:
        h = o->f8;
        f = 1;
        EventScript_SyncUnitActorDirectionAndPlacement(h);
        t = (Unit_GetProperty(h, 8) & 0x40) ? f : 0;
        if (t != 0) f = 0;
        if (f != 0 && SaveData_GetFlag(0x620) == 0) Battle_SetUnitReadinessToOneHundred(h);
        g = 1;
        t = (Unit_GetProperty(h, 8) & 1) ? g : 0;
        if (t == 0) {
            if (chk(h, 4) == 0) g = 0;
        }
        if (g != 0 && SaveData_GetFlag(0x61d) != 0) {
            u8 *p = (u8 *)Unit_GetProperty(h, 1);
            u32 sv = *(u16 *)(p + 0x18);
            u32 x1 = SaveData_GetByteVariable(0x174);
            u32 x2 = SaveData_GetByteVariable(0x175);
            Battle_SetUnitAiProgramOverride(h, x1, x2);
            *(u16 *)(p + 0x18) = sv;
        }
        if (f != 0 && MenuGraphics_GetUnitStripState() == 1) {
            o->fd = 13;
            return;
        }
        o->fd = 14;
        break;
    case 13:
        h = o->f8;
        if (MenuGraphics_AppendUnitResourceLoad(h) == 0) return;
        Unit_AssignNumber(h);
        o->fd = 14;
        break;
    case 14:
        EventScript_FinalizeTaskContext(s);
        break;
    }
}
