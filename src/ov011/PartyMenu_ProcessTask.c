#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 b7 : 1;
    s32 b8 : 1;
    s32 b9 : 1;
    s32 b10 : 1;
    s32 rest : 21;
} Fl;

typedef struct {
    void *o;
    u8 pad4[0x6a];
    u8 b6e;
    u8 b6f;
} Sub;

typedef struct {
    u8 pad0[8];
    void *tab[25];
    Sub *p6c;
    u8 pad70[0xc8 - 0x70];
    s32 fc8;
    s32 fcc;
    s32 fd0;
    u8 padd4[0x5ec - 0xd4];
    u16 h5ec;
    u16 h5ee;
    u16 h5f0;
    u8 pad5f2[2];
    s32 f5f4;
    s32 f5f8;
    s32 f5fc;
    u16 h600;
    u8 b602;
    u8 b603;
    u8 b604;
    u8 pad605[4];
    s8 b609;
    u8 pad60a[3];
    u8 b60d;
    s8 b60e;
    u8 pad60f[3];
    u8 b612;
    u8 pad613[9];
    s32 f61c;
    Fl fl;
} G;

typedef struct {
    u8 pad0[8];
    s32 st;
} Task;

extern G *gPartyMenu;

extern s32 func_0211196c(void);
extern s32 ItemInfo_GetSharedGraphicsData(void);
extern void MapCursor_SetMoveCallback(void *);
extern G *PartyMenu_CreateContext(Task *);
extern void func_ov011_0213eb70(void);
extern void func_ov011_0213eaa8(G *);
extern void func_ov011_0213fc90(G *);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 FileEntry_AreAllDone(void);
extern void func_02020070(s32);
extern void func_ov011_0213ca74(G *);
extern void func_ov011_0213fd48(G *, s32);
extern s32 EventScript_IsMapViewMoveDone(void);
extern void Obj_SetCurrentById(s32);
extern void PartyMenu_UpdateChoiceAvailability(G *);
extern void func_ov011_02134688(s32);
extern void MapCursor_SetSuspended(s32);
extern void func_020a0798(s32);
extern s32 func_0208ac10(void);
extern s32 func_ov011_0214281c(void);
extern void func_ov011_0213dc54(G *);
extern void func_ov011_0213dad0(G *);
extern s32 func_ov011_0213dc90(G *);
extern s32 PartyMenu_ProcessViewRequest(G *);
extern s32 func_ov011_0213ff04(void *);
extern void PartyMenu_UpdateTextPanel(G *);
extern void PartyMenu_ShowMessagePanel(G *, s32);
extern void func_0210a9d0(s32);
extern void func_0210a9e0(s32, s32);
extern void func_020e6328(s32);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void func_0208a55c(s32, s32, s32);
extern void func_020e02b8(s32);
extern s32 func_0208a5bc(void);
extern s32 func_0208a5d4(void);
extern s32 PartyMenu_PollCommandSelectionWindow(G *);
extern s32 PartyMenu_OpenActionMessageWindow(G *);
extern s32 PartyMenu_PollChoiceTaskState(G *);
extern s32 func_ov011_0213f1fc(s32, void *, s32, s32, s32);
extern s32 PartyMenu_PollWindowInput(void *, s32, s32, s32);
extern void UiTextPanel_HideById(s32);
extern void Obj_RequestCloseById(s32);
extern s32 HelpWindow_IsClosed(void);
extern void Sound_PlayMenuEffect(s32);
extern void func_ov011_0213dcd8(G *, s32, s32, s32, s32);
extern s32 HelpWindow_IsReady(void);
extern void func_ov011_0213e7fc(G *, void *);
extern void MapCursor_SetTilePosition(s32, s32);
extern void Obj_DestroyById(void *);
extern void HelpWindow_RequestClose(void);
extern s32 func_02101b84(void);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern void func_0208ac20(s32);
extern s32 func_ov011_0213fe90(G *, s32, s32, s32);
extern s32 UiTextPanel_GetStateById(s32);
extern s32 HelpWindow_IsCreated(void);
extern void func_ov011_0213d2fc(G *);
extern s32 func_ov011_0213d340(G *);
extern void func_ov011_0213ead8(G *);
extern void func_ov011_0213f154(G *);
extern void PartyMenu_FreeContext(void);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern s32 MapCursor_GetMode(void);
extern s32 PartyMenu_AreItemInfoTextTransfersComplete(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, s32, s32);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 func_0210aa84(void);
extern void func_020e639c(void);
extern void func_0210aa58(void);
extern void func_ov011_02140ee4(G *);
extern s32 func_020e02d4(s32);
extern s32 func_ov011_0213e984(G *, u32, s32);
extern void func_ov011_021429cc(Sub *);
extern void MapCursor_GetTilePosition(s16 *, s32, s16 *);
extern void *PartyMenu_FindEntryAtTile(G *, s32, s32);
extern s32 Unit_GetProperty(void *, s32);
extern void func_02024cac(void);
extern void func_ov011_02142b58(Sub *, s32);
extern s32 func_02024ccc(void);
extern s32 func_ov011_02142aec(void);
extern s32 MenuSpritePalette_CopyBuffer(void);
extern s32 Task_Create(s32, void *, s32, s32);
extern void MenuSpritePalette_PollTintTask(void);
extern void func_ov011_02140fc4(void);
extern void func_02024cf0(s32, s32, void *, G *);
extern void Sound_PlayMenuHenseiEffect(s32);
extern s32 func_02024d5c(void);
extern void ItemInfo_RequestRefresh(void);
extern s32 func_020a2840(s32);
extern void func_020a2824(void);
extern void func_020e63cc(s32);
extern void func_0210aac8(s32);
extern void PartyMenu_ReconcileEquipmentCounts(G *);
extern s32 func_020e6448(void);
extern s32 func_0210aaf0(void);

static inline s32 in_box(s32 px, s32 py, s32 l, s32 t, s32 w, s32 h) {
    s32 r = l + w;
    s32 b = t + h;
    if (px < l || px > r) return 0;
    if (py < t || py > b) return 0;
    return 1;
}

static inline s32 flag_set(s32 v, s32 m) {
    switch (v & m) {
    default: return 1;
    case 0: return 0;
    }
}

void PartyMenu_ProcessTask(Task *task) {
    G *g = gPartyMenu;
    u16 b;
    u32 a;
    u32 c;
    s16 sC, sA, s8_, s6;
    u8 x5, x4;
    void *q;
    s32 x;

    switch (task->st) {
    case 3:
        if (func_0211196c() == 0) return;
        if (ItemInfo_GetSharedGraphicsData() == 0) return;
        MapCursor_SetMoveCallback(PartyMenu_AreItemInfoTextTransfersComplete);
        g = PartyMenu_CreateContext(task);
        func_ov011_0213eb70();
        func_ov011_0213eaa8(g);
        func_ov011_0213fc90(g);
        task->st = 6;
        return;
    case 6:
        if (UiResource_AreLoadsComplete() == 0) return;
        if (FileEntry_AreAllDone() == 0) return;
        func_02020070(0x800);
        func_ov011_0213ca74(g);
        g->b604 = 2;
        g->fl.b10 = 1;
        g->b602 = 0x20;
        task->st = 7;
        return;
    case 7:
        func_ov011_0213fd48(g, g->b604);
        task->st = 8;
        return;
    case 8:
        if (EventScript_IsMapViewMoveDone() == 0) {
            if (g->fl.b7 == 0) return;
        }
        g->fl.b7 = 0;
        if (g->fcc != -1) {
            Obj_SetCurrentById(g->fcc);
            PartyMenu_UpdateChoiceAvailability(g);
        }
        if (g->fc8 != 0) {
            func_ov011_02134688(g->fc8);
            g->fc8 = 0;
        }
        task->st = g->b602;
        return;
    case 32:
        MapCursor_SetSuspended(1);
        func_020a0798(4);
        if (func_0208ac10() == 5) {
            g->b612 = 4;
            g->h5f0 = 0xc35b;
            g->b602 = 0x22;
        } else if (func_0208ac10() == 1) {
            g->b612 = 4;
            g->h5f0 = 0xcb93;
            g->b602 = 0x21;
        } else if (func_ov011_0214281c() != 0) {
            g->b612 = 4;
            g->h5f0 = 0xcb9e;
            g->b602 = 0x22;
        } else {
            g->b602 = 0x35;
        }
        task->st = 0x1c;
        return;
    case 9:
        func_ov011_0213dc54(g);
        func_ov011_0213dad0(g);
        task->st = 10;
        return;
    case 10:
        if (func_ov011_0213dc90(g) == 0) return;
        task->st = PartyMenu_ProcessViewRequest(g);
        return;
    case 28:
        if (func_ov011_0213ff04(g->p6c->o) == 0) return;
        if (func_0208ac10() == 0 || func_0208ac10() == 4) {
            PartyMenu_UpdateTextPanel(g);
            PartyMenu_ShowMessagePanel(g, 1);
        }
        if (func_0208ac10() == 5) {
            func_0210a9d0(0);
            func_0210a9e0(0, -14);
            func_020e6328(0);
            UiTextPanel_SetGroupOffset(0, 0, -32);
            PartyMenu_ShowMessagePanel(g, 0);
        }
        func_0208a55c(0x30, 0x10, 0);
        task->st = 0x1e;
        return;
    case 29:
        func_020e02b8(0);
        func_0208a55c(0x31, 0x10, 0);
        task->st = 0x1e;
        return;
    case 30:
        if (func_0208a5bc() == 0) return;
        if (func_0208a5d4() == 0 && g->fcc != -1) Obj_SetCurrentById(g->fcc);
        task->st = g->b602;
        return;
    case 31:
        MapCursor_SetSuspended(1);
        func_020a0798(4);
        g->b602 = 0x12;
        task->st = 0x1d;
        return;
    case 11:
        task->st = PartyMenu_PollCommandSelectionWindow(g);
        return;
    case 22:
        if (func_ov011_0213dc90(g) != 0) task->st = 0x17;
        return;
    case 23:
        task->st = PartyMenu_OpenActionMessageWindow(g);
        return;
    case 24:
        task->st = PartyMenu_PollChoiceTaskState(g);
        return;
    case 25:
        g->fd0 = func_ov011_0213f1fc(g->h5f0, 0, 0, g->b612, 0);
        task->st = 0x1a;
        return;
    case 26:
        if (PartyMenu_PollWindowInput(&g->fd0, 0, g->b612, 0) != 0) task->st = g->b602;
        return;
    case 27:
        UiTextPanel_HideById(0x26);
        UiTextPanel_HideById(0x23);
        func_020a0798(4);
        Obj_RequestCloseById(g->fcc);
        task->st = 0xb;
        return;
    case 12:
        if (HelpWindow_IsClosed() == 0) return;
        Sound_PlayMenuEffect(0xb);
        g->fd0 = func_ov011_0213f1fc(0xcb75, 0, 0, 1, 0);
        task->st = 0xd;
        return;
    case 13:
        if (PartyMenu_PollWindowInput(&g->fd0, 0, 1, 0) == 0) return;
        func_ov011_0213dcd8(g, 1, 0, 1, 1);
        task->st = 0xe;
        return;
    case 14:
        if (HelpWindow_IsReady() == 0) return;
        if (g->fcc != -1) Obj_SetCurrentById(g->fcc);
        task->st = 0xb;
        return;
    case 15:
        g->h5ec = g->h5ee;
        g->fl.b1 = 1;
        g->h600 = 1;
        g->b603 = task->st;
        task->st = 9;
        return;
    case 16:
        if (g->fl.b1 != 0) return;
        PartyMenu_UpdateChoiceAvailability(g);
        switch (g->h5ee) {
        case 0xa:
            task->st = 0x1f;
            return;
        case 0xc:
            func_ov011_0213e7fc(g, g->tab[0]);
            MapCursor_SetTilePosition(g->p6c->b6e, g->p6c->b6f);
            Obj_DestroyById(&g->fcc);
            task->st = 0x24;
            return;
        case 0x14:
            if (g->h600 != 1) {
                g->h5ee = g->h600;
                g->b602 = g->b603;
                task->st = 0x32;
                return;
            }
            HelpWindow_RequestClose();
            g->fl.b0 = 0;
            task->st = 0x33;
            return;
        case 0x15:
            g->h5ee = g->h600;
            g->b602 = g->b603;
            task->st = 0x34;
            return;
        default:
            if (g->h600 != 1) {
                g->h5ee = g->h600;
                g->b602 = g->b603;
            } else {
                g->h5ec = 1;
                g->b602 = 9;
            }
            task->st = 0x32;
            return;
        }
    case 50:
        if (func_02101b84() == 0) return;
        if (ItemInfo_IsDetailTransitioning() == 0) task->st = g->b602;
        return;
    case 51:
        if (func_02101b84() == 0) return;
        if (ItemInfo_IsDetailTransitioning() != 0) return;
        if (HelpWindow_IsClosed() == 0) return;
        g->h5ee = 0;
        UiTextPanel_SetGroupOffset(0, 0, -32);
        PartyMenu_ShowMessagePanel(g, 0);
        g->b602 = 0x35;
        g->b604 = 2;
        task->st = 7;
        return;
    case 52:
        if (func_02101b84() == 0) return;
        if (ItemInfo_IsDetailTransitioning() == 0) task->st = g->b602;
        return;
    case 33:
        g->b602 = 0x23;
        task->st = 0x19;
        return;
    case 34:
        g->b602 = 0x35;
        task->st = 0x19;
        return;
    case 35:
        g->b604 = 3;
        g->b602 = 9;
        task->st = 7;
        return;
    case 36:
        if (g->fcc != -1) return;
        if (func_ov011_0213ff04(g->p6c->o) == 0) return;
        func_0208ac20(2);
        *(u32 *)&g->fl |= 0x60;
        g->b602 = 0x35;
        g->b604 = 2;
        g->h5ec = 1;
        task->st = 7;
        return;
    case 17:
        task->st = func_ov011_0213fe90(g, task->st, 0xb, 1);
        return;
    case 21:
        task->st = func_ov011_0213fe90(g, task->st, 0x10, 0);
        return;
    case 18:
        x = UiTextPanel_GetStateById(0x20);
        if (x != 0 && x < 5) return;
        task->st = 0x14;
        return;
    case 20:
        if (HelpWindow_IsCreated() != 0) return;
        func_ov011_0213dc54(g);
        func_ov011_0213d2fc(g);
        task->st = 0x39;
        return;
    case 57:
        if (func_ov011_0213d340(g) == 0) return;
        func_ov011_0213ead8(g);
        Obj_DestroyById(&g->fcc);
        func_ov011_0213f154(g);
        PartyMenu_FreeContext();
        MapCursor_SetMoveCallback(0);
        task->st = 2;
        return;
    case 55:
        if (func_0208ac10() == 0 || func_0208ac10() == 4) {
            g->fl.b2 = 1;
            PartyMenu_UpdateTextPanel(g);
            PartyMenu_ShowMessagePanel(g, 1);
        }
        task->st = 0x35;
        return;
    case 53:
        a = Pad_GetPressed();
        b = Pad_GetRepeat() & 0x300;
        c = Touch_GetFlags();
        if (MapCursor_GetMode() != 5) {
            func_020a0798(5);
            MapCursor_SetSuspended(0);
        }
        if (PartyMenu_AreItemInfoTextTransfersComplete() == 0) return;
        if (c & 2) {
            if (Touch_GetPos(&x5, &x4) != 0) {
                if (HitRects_HasOtherHitAt(0, x5, x4) == 0) {
                    MapCursor_GetScreenPosition(&s8_, &s6);
                    {
                        s32 px, py, l, t, r, bb;
                        s32 in;
                        l = s8_ - 16;
                        t = s6 - 8;
                        r = l + 32;
                        bb = t + 16;
                        py = x4;
                        px = x5;
                        if (px < l || px > r) in = 0;
                        else if (py < t || py > bb) in = 0;
                        else in = 1;
                        if (in) a = 1;
                    }
                } else if (UiTextPanel_GetTouchStateById(0x23) == 3) {
                    a = 0x400;
                } else if (UiTextPanel_GetTouchStateById(0x26) == 3) {
                    a = 2;
                }
            }
        }
        if (a & 0x400) {
            if (func_0208ac10() == 0 || func_0208ac10() == 4) {
                if (g->fl.b8 != 0) {
                    Sound_PlayMenuEffect(0xa);
                    return;
                }
                Sound_PlayMenuEffect(1);
                g->h5ee = 0x13;
                g->f5f4 = -1;
                g->f5f8 = -1;
                g->f5fc = -1;
                func_020e02b8(0);
                UiTextPanel_HideById(0x23);
                UiTextPanel_HideById(0x26);
                func_020a0798(4);
                MapCursor_SetSuspended(1);
                task->st = 0xf;
                return;
            }
        }
        if (a & 2) {
            if (g->fl.b4 == 0) {
                Sound_PlayMenuEffect(0xa);
                return;
            }
            Sound_PlayMenuEffect(4);
            if (func_0208ac10() == 5) {
                if (func_0210aa84() != 0) {
                    g->h5ee = 0x14;
                    task->st = 0x17;
                    return;
                }
                UiTextPanel_HideById(0x26);
                func_020e639c();
                func_0210aa58();
                func_ov011_02140ee4(g);
                task->st = 0x1f;
                return;
            }
            task->st = 0x1f;
            return;
        }
        if (a & 1) {
            x = func_020e02d4(0);
            if (x == 0 || (u32)(x - 3) <= 1) {
                g->fl.b2 = 0;
                if (x == 0) g->fl.b2 = 1;
                func_020a0798(4);
                func_ov011_0213e7fc(g, g->tab[g->b609]);
                func_ov011_021429cc(g->p6c);
                task->st = 0x36;
                return;
            }
        } else {
            if (func_ov011_0213e984(g, b, 0) == 0x11) {
                MapCursor_SetTilePosition(g->p6c->b6e, g->p6c->b6f);
                g->fl.b2 = 1;
            }
        }
        MapCursor_GetTilePosition(&sC, 0, &sA);
        q = PartyMenu_FindEntryAtTile(g, (u8)sC, (u8)sA);
        if (q != g->p6c) g->fl.b2 = 1;
        if (q != 0 && g->fl.b2 != 0) {
            if (func_ov011_0213ff04(*(void **)q) != 0) {
                func_ov011_0213e7fc(g, q);
                g->fl.b2 = 0;
            }
        }
        if (q != 0) return;
        func_020e02b8(0);
        return;
    case 54:
        if (g->fl.b2 != 0) {
            if (func_ov011_0213ff04(g->p6c->o) != 0) g->fl.b2 = 0;
        }
        if (g->fl.b2 != 0) return;
        MapCursor_SetTilePosition(g->p6c->b6e, g->p6c->b6f);
        if (func_0208ac10() == 5 && flag_set(Unit_GetProperty(g->p6c->o, 8), 0x200)) {
            Sound_PlayMenuEffect(0xb);
            g->b612 = 1;
            g->fd0 = func_ov011_0213f1fc(0xcb75, 0, 0, g->b612, 0);
            g->b602 = 0x35;
            task->st = 0x1a;
            return;
        }
        g->h5ec = 1;
        g->b604 = 1;
        g->fl.b7 = 1;
        task->st = 0x38;
        UiTextPanel_HideById(0x26);
        return;
    case 56:
        if (UiTextPanel_GetStateById(0x26) != 0) return;
        g->b602 = 9;
        task->st = 7;
        return;
    case 37:
        MapCursor_SetSuspended(1);
        g->b604 = 0;
        func_ov011_0213fd48(g, 0);
        func_020e02b8(0);
        task->st = 0x26;
        return;
    case 38:
        if (EventScript_IsMapViewMoveDone() == 0) return;
        if (func_020e02d4(0) != 0) return;
        Obj_DestroyById(&g->fcc);
        func_ov011_0213d2fc(g);
        task->st = 0x27;
        return;
    case 39:
        if (func_ov011_0213d340(g) == 0) return;
        func_020a2840(0);
        func_ov011_0213ead8(g);
        func_ov011_0213f154(g);
        func_020a2824();
        task->st = 0x28;
        return;
    case 40:
        func_02024cac();
        func_ov011_02142b58(g->p6c, g->b60d);
        task->st = 0x29;
        return;
    case 41:
        if (func_02024ccc() == 0) return;
        if (func_ov011_02142aec() == 0) return;
        if (MenuSpritePalette_CopyBuffer() == 0) return;
        g->f61c = Task_Create(5, MenuSpritePalette_PollTintTask, 0, 0xa9);
        func_02024cf0(g->p6c->b6e, g->p6c->b6f, func_ov011_02140fc4, g);
        Sound_PlayMenuHenseiEffect(4);
        task->st = 0x2a;
        return;
    case 42:
        if (func_02024d5c() == 0) return;
        if (g->f61c == 0) task->st = 0x2b;
        return;
    case 43:
        ItemInfo_RequestRefresh();
        task->st = 0x2c;
        return;
    case 44:
        if (func_020a2840(1) == 0) return;
        func_ov011_0213fc90(g);
        task->st = 0x2d;
        return;
    case 45:
        if (UiResource_AreLoadsComplete() == 0) return;
        func_ov011_0213eaa8(g);
        func_ov011_0213ca74(g);
        task->st = 0x2e;
        return;
    case 46:
        if (func_ov011_0213ff04(g->p6c->o) == 0) return;
        g->h5ee = 6;
        MapCursor_SetSuspended(0);
        func_020a0798(4);
        g->b604 = 1;
        g->b602 = 0xf;
        task->st = 7;
        return;
    case 47:
        func_020e63cc(-func_0210aa84());
        func_0210aac8(-func_0210aa84());
        PartyMenu_ReconcileEquipmentCounts(g);
        g->b60e = 0x20;
        task->st = 0x31;
        return;
    case 49: {
        s32 u = func_020e6448();
        s32 w = func_0210aaf0();
        if (u == 0 || w == 0) return;
        if (g->b60e > 0) {
            g->b60e = g->b60e - 1;
            return;
        }
        UiTextPanel_HideById(0x26);
        func_020e639c();
        func_0210aa58();
        task->st = 0x1f;
        return;
    }
    case 48:
        func_ov011_02140ee4(g);
        UiTextPanel_HideById(0x26);
        func_020e639c();
        func_0210aa58();
        task->st = 0x1f;
        break;
    }
}
