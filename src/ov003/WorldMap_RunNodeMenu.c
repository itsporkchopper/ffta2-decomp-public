#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 h14;
    u16 h16;
    u8 pad18[2];
    u8 cnt;
    u8 b1b;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0x4c - 0x39];
} W;

typedef struct {
    u8 pad[6];
    u8 b6;
    u8 pad7;
} R8;

typedef struct {
    u8 pad[0x15];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
} Fl;

typedef struct {
    u8 pad[0x9c];
    u8 b0 : 1;
    u8 pad9d[4];
    u8 ba1;
} Z;

typedef struct {
    u8 pad[0xc];
    void (*fn)(u32);
} Self;

extern u8 *gWorldMap;

extern u32 Auction_GetSavedState(void);
extern void WorldMap_SetMenuButtonVisible(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Msg_GetString(s32, void *, void *);
extern u16 EventScript_GetSavedEventState(void);
extern u8 SaveData_GetByteVariable(u32);
extern u8 *Auction_GetAssignmentGroupData(s32);
extern s32 WorldMap_IsAreaEntryEnabled(u32);
extern s32 Obj_CreateListWindow(W *, u8 *);
extern void Obj_DisableChoiceById(s32, u32);
extern s32 func_0201d61c(void);
extern void Obj_GetRectById(s32, R8 *);
extern void Obj_TranslateById(s32, s32, s32);
extern void Obj_RequestOpenById(s32);
extern s32 Obj_GetStateById(s32);
extern void Obj_SetCurrentById(s32);
extern void Obj_ClearCurrentById(s32);
extern u32 Obj_GetChoiceIndexById(s32);
extern void Obj_CloseAndDestroy(Self *, s32 *, s32);
extern void WorldMap_RunScreenFade(Self *, u32);
extern void func_0201f578(u32, u32);
extern s32 EventScript_QueueSceneEntry(s32);
extern void WorldMap_ExitAndRequestScene(Self *, s32);
extern void WorldMap_ResetAuctions(void);
extern void WorldMap_RefreshAuctionLineup(u32);
extern void EventScript_PopQueuedScript(void);
extern void EventScript_Enqueue(s16);
extern s32 EventScript_LoadResourcesFromSavedSelection(s32);
extern u32 WorldMap_ProcessPendingActions(Self *, s32, s32);
extern void WorldMap_UpdateAuctionState(Self *);

void WorldMap_RunNodeMenu(Self *self, u32 unused, Fl *p)
{
    W w;
    s32 h;
    R8 rr;
    u32 tick;
    s8 a;
    s8 b;
    s8 c;
    s8 d;
    s8 e;
    u8 *buf;
    s32 r5;
    Z *z;
    u32 t;
    s32 i;
    u8 *r7;
    s32 k;

    z = (Z *)Auction_GetSavedState();
    a = -1;
    buf = gWorldMap + 0xb4;
    buf += 0x8800;
    b = a;
    c = a;
    d = a;
    e = a;
    WorldMap_SetMenuButtonVisible(0);
    MI_CpuFill8(&w, 0, 0x4c);
    w.f4 = 1;
    w.f10 = 1;
    w.b38 = 0x48;
    w.f8 = 3;
    w.h14 = 4;
    w.f24 = 0;
    w.f0 = 0;
    w.h16 = 0;
    w.cnt = 0;
    w.fc = 0;
    w.f20 = 0;
    MI_CpuFill8(buf, 0, 0x510);
    if (p->f1) {
        Msg_GetString(0x233e, buf + 4 + w.cnt * 4, buf + 4 + 0x400);
        a = (s8)w.cnt;
        w.cnt++;
    }
    k = -1;
    if (p->f0) {
        Msg_GetString(k + 0x2340, buf + 4 + w.cnt * 4, buf + 4 + 0x400);
        k = w.cnt;
        b = (s8)k;
        w.cnt = k + 1;
    }
    if (p->f3) {
        w.f20 = 0;
        Msg_GetString(0x2341, buf + 4 + w.cnt * 4, buf + 4 + 0x400);
        c = (s8)w.cnt;
        w.cnt++;
    }
    if (p->f2) {
        tick = EventScript_GetSavedEventState();
        r5 = SaveData_GetByteVariable(0x16);
        i = 0;
        goto lc;
    lb:
        r7 = Auction_GetAssignmentGroupData(i);
        if (r7[0] != r5) goto ln;
        r5 = 0;
        if (r7[1] != 0) {
            if (WorldMap_IsAreaEntryEnabled(r7[1]) != 0) r5 = 1;
        }
        t = *(u16 *)(r7 + 2);
        if (t != 0) {
            if ((s32)tick >= (s32)t) r5 = 1;
        }
        if (r5 != 0) {
            Msg_GetString(0x2340, buf + 4 + w.cnt * 4, buf + 4 + 0x400);
            e = (s8)w.cnt;
            w.cnt++;
        }
        goto ld;
    ln:
        i++;
    lc:
        if (i < 8) goto lb;
    ld:;
    }
    if (p->f5) {
        Msg_GetString(0x2390, buf + 4 + w.cnt * 4, buf + 4 + 0x400);
        d = (s8)w.cnt;
        w.cnt++;
    }
    w.b1b = 0;
    buf[0] = w.cnt;
    h = Obj_CreateListWindow(&w, buf);
    if (EventScript_GetSavedEventState() < 0x5a && k >= 0) Obj_DisableChoiceById(h, k & 0xff);
    if (func_0201d61c() != 0 && k >= 0) Obj_DisableChoiceById(h, k & 0xff);
    Obj_GetRectById(h, &rr);
    Obj_TranslateById(h, 0, (s16)(u16)(0x58 - (rr.b6 / 2)));
    Obj_RequestOpenById(h);
    i = 1;
    tl1: if (Obj_GetStateById(h) != 2) {
        self->fn(i);
        goto tl1;
    }
    Obj_SetCurrentById(h);
    r5 = 0;
    i = 1;
    for (;;) {
        if (Obj_GetStateById(h) == 7) {
            r5 = 1;
            break;
        }
        if (Obj_GetStateById(h) == 9) break;
        self->fn(i);
    }
    Obj_ClearCurrentById(h);
    i = Obj_GetChoiceIndexById(h);
    Obj_CloseAndDestroy(self, &h, 0);
    if (r5 != 0) {
        if (a == i) {
            WorldMap_RunScreenFade(self, 0x21);
            func_0201f578(4, 1);
            WorldMap_ExitAndRequestScene(self, EventScript_QueueSceneEntry(4));
        }
        if (b == i) {
            WorldMap_RunScreenFade(self, 0x21);
            func_0201f578(4, 2);
            WorldMap_ExitAndRequestScene(self, EventScript_QueueSceneEntry(3));
        }
        if (c == i) {
            WorldMap_RunScreenFade(self, 1);
            func_0201f578(4, 4);
            WorldMap_ExitAndRequestScene(self, EventScript_QueueSceneEntry(5));
        }
        if (e == i) {
            WorldMap_RunScreenFade(self, 1);
            if (z->b0 == 0 && EventScript_GetSavedEventState() == 0x172) {
                WorldMap_ResetAuctions();
                z->b0 = 1;
                z->ba1 |= 8;
            }
            WorldMap_RefreshAuctionLineup(SaveData_GetByteVariable(0x16));
            func_0201f578(4, 3);
            WorldMap_ExitAndRequestScene(self, EventScript_QueueSceneEntry(2));
        }
        if (d == i) {
            EventScript_QueueSceneEntry(0xd);
            EventScript_PopQueuedScript();
            EventScript_Enqueue(2);
            EventScript_LoadResourcesFromSavedSelection(1);
            WorldMap_ProcessPendingActions(self, 0xd, 1);
            WorldMap_UpdateAuctionState(self);
        }
    }
    WorldMap_SetMenuButtonVisible(1);
}
