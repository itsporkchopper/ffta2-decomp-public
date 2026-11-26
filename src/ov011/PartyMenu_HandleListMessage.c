#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 padaa[0xc4 - 0xaa];
    u32 pad5 : 5;
    u32 f5 : 1;
} Rec;

typedef struct {
    u32 *p0;
    u8 pad4[0xc8 - 4];
    void *c8;
} In;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} Msg;

typedef struct Self Self;
struct Self {
    u8 pad0[0x7c];
    Rec *rec;
    u8 pad80[4];
    In *in;
    u8 x88[0x1dc - 0x88];
    void (*cb1dc)(Self *);
    u8 pad1e0[4];
    s32 (*cb1e4)(Self *, u32 *);
    void (*cb1e8)(Self *);
    s32 (*cb1ec)(Self *, u32 *);
    s32 (*cb1f0)(Self *, u8);
    s32 w1f4;
    u32 w1f8;
    s8 b1fc;
    s8 b1fd;
    u16 h1fe;
    u16 h200;
    u8 pad202[0x211 - 0x202];
    u8 b211;
    u8 pad212[0x21c - 0x212];
    u32 lo : 8;
    s32 f8 : 1;
    s32 pad9 : 5;
    s32 f14 : 1;
    s32 f15 : 1;
};

extern void PartyMenu_InitConfiguredWindow(Self *, u32 *);
extern void func_ov011_021348c8(Self *);
extern void PartyMenu_UpdateAuxiliaryItemPanels(Self *);
extern void func_ov011_021349ec(Self *);
extern s32 func_ov011_02134a6c(Self *, void *);
extern void func_ov011_02134638(Self *);
extern void PartyMenu_BeginListMessage(Self *);
extern void func_ov011_0213471c(Self *);
extern s32 func_ov011_0213ea98(In *, u16);
extern s32 func_ov011_0213ff04(u8 *);
extern s32 PartyMenu_PollWindowInput(s32 *, u8 *, u8, u32);
extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern s32 func_020e02d4(s32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiTextPanel_HideById(s32);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiTextPanel_GetStateById(s32);
extern s32 UiList_HandleInput(Rec *, u32, u32, u32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(Rec *, s32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(Rec *, s32);
extern void MapCursor_SetSuspended(s32);
extern void func_020e02b8(s32);
extern s32 Stub_ReturnZero(Self *, s32);

s32 PartyMenu_HandleListMessage(Self *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        break;
    case 3:
        func_ov011_021348c8(self);
        if (func_020e02d4(0) == 0) {
            self->f8 = 1;
        }
        break;
    case 5:
        if (self->rec != 0) {
            HitRects_Register((u8 *)self + 0x88);
        }
        break;
    case 4:
        if (self->rec != 0) {
            HitRects_Unregister((u8 *)self + 0x88);
        }
        PartyMenu_UpdateAuxiliaryItemPanels(self);
        UiTextPanel_HideById(0x22);
        break;
    case 6:
        func_ov011_021349ec(self);
        break;
    case 12: {
        u32 a = Pad_GetPressed();
        u32 b = Pad_GetRepeat();
        u32 c = Pad_GetHeld();
        u32 d = Touch_GetFlags();
        if (d & 2) {
            if (UiTextPanel_GetTouchStateById(0x22) == 3) {
                a = 0x400;
            } else if (UiTextPanel_GetTouchStateById(0x20) == 3) {
                a = 0x800;
            }
        }
        if (UiList_HandleInput(self->rec, a, b, c, d) == 0) {
            if (a & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(self->rec, 0x8003);
            } else if (b & 0x300) {
                self->h200 = b;
                UiList_SendIndexedControlEvent(self->rec, 0x8004);
            } else if (a & 0x400) {
                if (UiTextPanel_GetStateById(0x22) == 4) {
                    UiList_SendIndexedControlEvent(self->rec, 0x8005);
                }
            }
        }
        break;
    }
    case 8: {
        u32 v = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (v = 0, 1);
        if (self->rec != 0) {
            self->rec->f5 = v;
        }
        if (self->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->b1fc = 0;
            }
            if (self->f8) {
                if (func_ov011_0213ff04(PartyMenu_GetSelectedEntry(self)) != 0) {
                    self->f8 = 0;
                }
            }
            if (self->b1fc == 0 && !self->f14 && !self->f15) {
                UiObj_SetHitTestEnabled(self->rec, 1);
            }
        } else if (self->f14) {
            UiObj_SetHitTestEnabled(self->rec, 0);
            if (PartyMenu_PollWindowInput(&self->w1f4, &self->b211, 0, self->w1f8) != 0) {
                s32 r = 0;
                Msg m;
                s32 idx;
                if (self->cb1f0 != 0) {
                    r = self->cb1f0(self, self->b211);
                }
                MapCursor_SetSuspended(0);
                self->f14 = 0;
                if (r == 0) {
                    UiObj_SetHitTestEnabled(self->rec, 1);
                }
                m.w4 = 0x8000;
                if (self->rec == 0) {
                    idx = 0;
                } else {
                    idx = self->rec->h9e * (self->rec->ha6 + self->rec->ha4) + (self->rec->ha8 + self->rec->ha2);
                }
                m.w8 = idx;
                func_ov011_02134a6c(self, &m);
                if (self->b1fc == 0 && !self->f15) {
                    UiObj_SetHitTestEnabled(self->rec, 1);
                }
            }
        } else if (self->f15) {
            UiObj_SetHitTestEnabled(self->rec, 0);
            if (PartyMenu_PollWindowInput(&self->w1f4, 0, self->lo, 0) != 0) {
                MapCursor_SetSuspended(0);
                self->f15 = 0;
                func_ov011_02134638(self);
                func_020e02b8(0);
            }
        }
        break;
    }
    case 13:
        switch (msg[1] - 0x8000) {
        case 0:
        case 3:
            func_ov011_02134a6c(self, msg);
            break;
        case 1:
            if (self->cb1e4 != 0) {
                s32 r = self->cb1e4(self, msg);
                if (r >= 0) {
                    return r;
                }
                PartyMenu_BeginListMessage(self);
                return 1;
            }
            return 1;
        case 2:
            func_ov011_02134638(self);
            break;
        case 4:
            if (func_ov011_0213ea98(self->in, self->h200) == 0x11) {
                self->in->p0[2] = 0x15;
                self->in->c8 = self;
                if (self->cb1e8 != 0) {
                    self->cb1e8(self);
                }
                self->b1fd = func_ov011_02134a6c(self, msg);
                self->b1fc = 0;
                if (self->b1fd == 0) {
                    UiObj_SetHitTestEnabled(self->rec, 0);
                }
            }
            break;
        case 5:
            if (self->cb1ec != 0) {
                if (self->cb1ec(self, msg) != 0) {
                    PartyMenu_BeginListMessage(self);
                }
            }
            break;
        }
        break;
    case 2:
        if (self->cb1dc != 0) {
            self->cb1dc(self);
        }
        func_ov011_0213471c(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
