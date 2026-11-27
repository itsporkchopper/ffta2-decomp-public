#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"


typedef struct Self {
    u8 pad[0xc];
    void (*cb)(s32);
} Self;

typedef struct E8 {
    u8 b0, b1, b2, b3;
    u32 w4;
} E8;

typedef struct E18 {
    u8 pad[0x18];
} E18;

typedef struct E30 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    u8 pad1c[3];
    u8 b1f;
    u8 pad20[0x10];
} E30;

typedef struct Obj {
    u8 pad[0x50];
    s32 f50;
} Obj;

typedef struct G {
    u8 pad0[0xdc];
    u8 *fdc;
    u8 pade0[0x106 - 0xe0];
    s16 h106, h108, h10a, h10c;
    u8 pad10e[0x13c - 0x10e];
    E8 *f13c;
    E18 *f140;
    u8 pad144[0x164 - 0x144];
    u8 *f164;
    u8 pad168[0x1bc - 0x168];
    Obj *f1bc;
    s32 f1c0;
    s32 f1c4;
    u8 pad1c8[0x2d8 - 0x1c8];
    s32 f2d8, f2dc;
    u8 pad2e0[0x8360 - 0x2e0];
    E30 *f8360;
    s32 f8364;
    u8 pad8368[0x8388 - 0x8368];
    s16 h8388;
    u8 pad838a[0x838c - 0x838a];
    s32 f838c;
    u8 pad8390;
    u8 b8391;
    u8 b8392;
} G;

extern G *gWorldMap;
extern s8 gWorldMapMainMenuResumeState;
extern s8 gWorldMapSaveLoadOptionsMenuResumeState;

extern void *Auction_GetSavedState(void);
extern void SaveData_SetByteVariable(s32, s32);
extern void WorldMap_LoadAreaMap(Self *);
extern s32 SaveData_GetByteVariable(s32);
extern void func_ov003_021337f4(s32, s32);
extern void WorldMap_UpdateNodeStateEffects(s32);
extern void WorldMap_ResetNodeEntryPositions(s32);
extern void WorldMap_DestroyAreaLabel(void);
extern void WorldMap_HideAreaInfoPanel(void);
extern void WorldMap_EnterAreaView(Self *, s32, void *, s32);
extern void WorldMap_LoadNodeGraTexture(s32, Self *);
extern s32 EventScript_ProcessSceneActionWithStatusChecks(s32);
extern s32 UiWindow_PreparePendingEntryResults(void);
extern void WorldMap_SetMenuButtonVisible(s32);
extern u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void);
extern void WorldMap_RunScreenFade(Self *, s32);
extern void WorldMap_ProcessPendingActions(Self *, s32, s32);
extern void WorldMap_UpdateAuctionState(Self *);
extern s32 WorldMap_HasPendingNodeStateEffects(void);
extern u16 Pad_GetPressed(void);
extern u16 Pad_GetHeld(void);
extern u16 Pad_GetRepeat(void);
extern u16 Touch_GetFlags(void);
extern s32 WorldMap_HitTestSelectedNode(void);
extern s32 WorldMap_IsMenuButtonTouched(void);
extern void Touch_ClearFlags(void);
extern u16 WorldMap_AddAreaMapTouchDirectionKeys(u32);
extern void WorldMap_RunMenu(Self *);
extern s32 WorldMap_UpdateAreaCursor(u32, u16, u16 *, s32, s32 *, s32);
extern void WorldMap_PlaySound(s32);
extern u32 WorldMap_ProcessNodeEventActions(Self *, s32, s32);
extern u32 WorldMap_PrepareLinkedAreaExit(E18 *);
extern void WorldMap_UpdateNodeInfoPanel(E8 *, Self *, s32);
extern void WorldMap_RunNodeMenu(Self *, s32, E18 *);
extern s32 WorldMap_FindRoute(u8 *, s32, s32, s32, s32);
extern u32 WorldMap_TravelAreaRoute(Self *, u8 *, u8 *, s32, s32, s32);
extern void WorldMap_DestroyNodeLabel(s32);
extern void WorldMap_SetNodeInfoPanelVisible(s32);
extern void *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, s32, s32);
extern void UiText_Clear(void *);
extern void WorldMap_ExitAreaView(Self *, s32);

void WorldMap_RunAreaMap(Self *self0, s32 a1)
{
    s32 keys;
    s32 none;
    u16 keys2;
    s32 i;
    u16 fl;
    u16 k;
    E8 *e;
    u8 *hdr;
    u8 *bb;
    Self *self;
    s32 out;
    s32 res;
    s32 sv;
    s32 prev;
    s32 cur;
    E18 *base;
    s32 idx;
    s32 h;
    s32 t1;
    s32 n1;
    s8 *p3e;
    s8 *p3d;
    u16 *pfl;
    s32 *pout;
    s32 k6;
    s32 k10;

    self = self0;
    Auction_GetSavedState();
    gWorldMap->f1bc->f50 = 0;
    SaveData_SetByteVariable(0x14, 1);
    gWorldMap->h8388 = -1;
    gWorldMap->b8391 = 0;
    gWorldMap->b8392 = 0;
    WorldMap_LoadAreaMap(self);
    idx = SaveData_GetByteVariable(0x15);
    func_ov003_021337f4(idx, 1);
    i = 1;
    for (;;) {
        e = &gWorldMap->f13c[i];
        if (e->b1 <= idx && idx <= e->b2) {
            base = &gWorldMap->f140[e->b1];
            idx -= e->b1;
            break;
        }
        i++;
    }
    t1 = (s32)gWorldMap->f8360;
    n1 = gWorldMap->f8364;
    i = 0;
    goto c1;
b1:
    {
        s32 off = i * 0x30;
        if (idx != *(s32 *)(bb + off) && *(s32 *)((u8 *)t1 + off + 0x14) == 9) {
            func_ov003_021337f4(*(s32 *)(bb + off), 1);
        }
    }
    i++;
c1:
    bb = (u8 *)t1 + 0x18;
    if (i < n1) goto b1;
    WorldMap_UpdateNodeStateEffects(1);
    WorldMap_ResetNodeEntryPositions(idx);
    hdr = gWorldMap->fdc;
    WorldMap_DestroyAreaLabel();
    WorldMap_HideAreaInfoPanel();
    gWorldMap->h106 = idx;
    gWorldMap->h10c = gWorldMap->h106;
    gWorldMap->h108 = gWorldMap->h106;
    gWorldMap->h10a = -1;
    WorldMap_EnterAreaView(self, a1, hdr + 8, idx);
    WorldMap_LoadNodeGraTexture(gWorldMap->h108, self);
    i = EventScript_ProcessSceneActionWithStatusChecks(0xc);
    if (UiWindow_PreparePendingEntryResults() == 1 || i != 0) {
        WorldMap_SetMenuButtonVisible(0);
    }
    WorldMap_HideMenuButtonOnAuctionPhaseMismatch();
    if (a1 == 0 && gWorldMapMainMenuResumeState == 0 && gWorldMapSaveLoadOptionsMenuResumeState == 0) {
        WorldMap_RunScreenFade(self, 0);
    }
    sv = gWorldMap->f1c0;
    gWorldMap->f1c0 = gWorldMap->f1c4;
    gWorldMap->f838c = 0;
    gWorldMap->f2dc = 1;
    gWorldMap->f2d8 = 0;
    self->cb(2);
    WorldMap_ProcessPendingActions(self, 0xc, i);
    WorldMap_HideMenuButtonOnAuctionPhaseMismatch();
    self->cb(1);
    gWorldMap->f1bc->f50 = 1;
    p3e = &gWorldMapMainMenuResumeState;
    p3d = &gWorldMapSaveLoadOptionsMenuResumeState;
    pfl = &fl;
    pout = &out;
    k6 = 6;
    k10 = 10;
    cur = gWorldMap->f8364;
    keys = (s32)gWorldMap->f8360;
    i = 0;
    goto c2;
b2:
    ((E30 *)keys)->b1f = 1;
    keys += 0x30;
    i++;
c2:
    if (i < cur) goto b2;
    cur = -1;
    none = cur;
    prev = 1;
    gWorldMap->b8391 = prev;
    for (;;) {
        WorldMap_UpdateAuctionState(self);
        if (WorldMap_HasPendingNodeStateEffects() != 0) {
            fl = 0;
            keys = 0;
            keys2 = 0;
            k = 0;
        } else {
            fl = Pad_GetPressed();
            keys = Pad_GetHeld();
            keys2 = Pad_GetRepeat();
            k = Touch_GetFlags();
        }
        if (keys == 0 && k != 0) {
            if (k & 4) {
                cur = WorldMap_HitTestSelectedNode();
            } else if (k & 2) {
                if (WorldMap_IsMenuButtonTouched() != 0) {
                    fl = 0x400;
                } else if (cur == gWorldMap->h106) {
                    fl = 1;
                    Touch_ClearFlags();
                }
            } else if (k & 1) {
                keys = WorldMap_AddAreaMapTouchDirectionKeys(keys);
            }
        }
        if ((fl & 0x400) || *p3e > 0 || *p3d > 0) {
            WorldMap_RunMenu(self);
        }
        out = 0;
        res = WorldMap_UpdateAreaCursor(keys, keys2, pfl, e->b1, pout, idx);
        if (prev != out && (prev = out) != 0) {
            if (idx != cur) cur = none;
            WorldMap_PlaySound(k6);
        }
        if (res >= 0 && gWorldMap->h106 == idx && (fl & 1)) {
            gWorldMap->f1bc->f50 = 0;
            if (WorldMap_ProcessNodeEventActions(self, idx, 1) & 1) {
                switch (WorldMap_HideMenuButtonOnAuctionPhaseMismatch()) { case 0: goto L_db18; }
                goto L_db28;
            }
            gWorldMap->f1bc->f50 = 1;
            keys = gWorldMap->f8360[idx].f14;
            if (keys == 9) {
                if ((keys = WorldMap_PrepareLinkedAreaExit(&base[idx])) != 0) goto done;
            } else {
                switch (keys) {
                case 5: case 6: case 8: case 17: case 18: case 19: case 20:
                    WorldMap_UpdateNodeInfoPanel(e, self, 0);
                    WorldMap_RunNodeMenu(self, keys, &base[idx]);
                    break;
                case 10: case 11:
                    WorldMap_PlaySound(k10);
                    break;
                }
            }
        }
        WorldMap_UpdateNodeInfoPanel(e, self, 1);
        if (res >= 0 && (h = gWorldMap->h106, h != idx) && (fl & 1)) {
            if (WorldMap_FindRoute(hdr, idx, h, 1, e->b1) == 1) {
                WorldMap_PlaySound(1);
                gWorldMap->f1bc->f50 = 0;
                if (WorldMap_TravelAreaRoute(self, hdr, hdr + 8, idx, gWorldMap->h106, e->b1) == 0) {
                L_db18:
                    gWorldMap->f1bc->f50 = 1;
                }
            L_db28:
                idx = gWorldMap->h106;
                gWorldMap->f2d8 = 1;
                gWorldMap->f2dc = 0;
                keys = gWorldMap->f8360[idx].f14;
                if (keys == 9) {
                    if ((keys = WorldMap_PrepareLinkedAreaExit(&base[idx])) != 0) goto done;
                } else {
                    switch (keys) {
                    case 5: case 6: case 8: case 17: case 18: case 19: case 20:
                        WorldMap_UpdateNodeInfoPanel(e, self, 2);
                        WorldMap_RunNodeMenu(self, keys, &base[idx]);
                        break;
                    }
                }
            }
        }
        WorldMap_UpdateNodeStateEffects(1);
        self->cb(1);
    }
done:
    gWorldMap->f1bc->f50 = 0;
    gWorldMap->f1c0 = sv;
    gWorldMap->f2dc = 0;
    gWorldMap->f2d8 = 0;
    WorldMap_DestroyNodeLabel(0);
    gWorldMap->b8392 = 0;
    gWorldMap->b8391 = 0;
    WorldMap_SetNodeInfoPanelVisible(0);
    {
        void *p;
        p = UiElement_FindById(gWorldMap->f164 + 0x24, 0xb);
        UiText_SetString(p, 0, 0);
        UiText_Clear(p);
        p = UiElement_FindById(gWorldMap->f164 + 0x24, 0xe);
        UiText_SetString(p, 0, 0);
        UiText_Clear(p);
        p = UiElement_FindById(gWorldMap->f164 + 0x24, 0xf);
        UiText_SetString(p, 0, 0);
        UiText_Clear(p);
        p = UiElement_FindById(gWorldMap->f164 + 0x24, 0x10);
        UiText_SetString(p, 0, 0);
        UiText_Clear(p);
    }
    WorldMap_PlaySound(0x8002);
    SaveData_SetByteVariable(0x14, 0);
    WorldMap_ExitAreaView(self, keys);
    gWorldMap->f1bc->f50 = 1;
}
