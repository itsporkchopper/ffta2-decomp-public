#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
    s32 pad1 : 10;
    s32 f11 : 1;
    s32 f12 : 1;
    s32 f13 : 1;
} Rec;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 padaa[0xc4 - 0xaa];
    u32 pad : 5;
    u32 b5 : 1;
} Map;

typedef struct Self Self;
typedef struct Msg Msg;
struct Self {
    u8 pad0[0x7c];
    Map *map;
    u8 pad80[4];
    Rec *rec;
    u8 pad88[0x1dc - 0x88];
    void (*f1dc)(Self *);
    u8 pad1e0[4];
    s32 (*f1e4)(Self *, Msg *);
    u8 pad1e8[0x1f0 - 0x1e8];
    s32 (*f1f0)(Self *, u8);
    s32 w1f4;
    s32 w1f8;
    s8 b1fc;
    u8 pad1fd[0x208 - 0x1fd];
    s32 w208;
    s32 w20c;
    u8 pad210;
    u8 b211;
    u16 h212;
    u8 pad214[0x21c - 0x214];
    s32 lo : 12;
    s32 f12 : 1;
    s32 f13 : 1;
    s32 f14 : 1;
};

struct Msg {
    u32 w0;
    u32 w4;
    s32 w8;
};

extern void PartyMenu_InitConfiguredWindow(Self *, Msg *);
extern void func_ov011_021348c8(Self *);
extern void HitRects_Register(void *);
extern void func_ov011_021349ec(Self *);
extern void PartyMenu_ProcessPreviewListInput(Self *);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 func_02101b84(void);
extern void PartyMenu_PreviewEquipmentItem(Self *);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, s32, s32);
extern void MapCursor_SetSuspended(s32);
extern s32 func_ov011_02134a6c(Self *, Msg *);
extern void PartyMenu_CycleDisplayedAbilityGroup(Self *);
extern void func_020e0c78(s32, s32);
extern void *PartyMenu_GetSelectedEntry(Self *);
extern s32 func_021116a0(void *, s32);
extern s32 func_02111664(void *);
extern s32 func_02112928(u16, s32, s32);
extern void Sound_PlayMenuEffect(s32);
extern void HelpWindow_RequestClose(void);
extern s32 func_ov011_0213f1fc(u32, void *, s32, s32, s32);
extern void func_ov011_02134638(Self *);
extern void UiTextPanel_HideById(s32);
extern void HitRects_Unregister(void *);
extern void func_ov011_0213471c(Self *);
extern s32 Stub_ReturnZero(Self *, s32);

#pragma opt_propagation off
s32 PartyMenu_HandlePreviewListMessage(Self *self, Msg *m) {
    s32 r;
    switch (m->w0) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, m);
        break;
    case 3:
        func_ov011_021348c8(self);
        self->f12 = self->rec->f11;
        break;
    case 5:
        if (self->map != 0) {
            HitRects_Register((u8 *)self + 0x88);
        }
        break;
    case 6:
        func_ov011_021349ec(self);
        break;
    case 12:
        PartyMenu_ProcessPreviewListInput(self);
        break;
    case 8: {
        s32 v = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (v = 0, 1);
        Msg st;
        s32 w;
        if (self->map != 0) {
            self->map->b5 = v;
        }
        if (self->f13) {
            if (func_02101b84() == 0) {
                break;
            }
            PartyMenu_PreviewEquipmentItem(self);
            self->f13 = 0;
        }
        if (self->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->b1fc = 0;
            }
            if (self->b1fc == 0 && !self->f14) {
                UiObj_SetHitTestEnabled(self->map, 1);
            }
        } else if (self->f14) {
            UiObj_SetHitTestEnabled(self->map, 0);
            if (PartyMenu_PollWindowInput((u8 *)self + 0x1f4, (u8 *)self + 0x211, 0, self->w1f8) != 0) {
                r = 0;
                if (self->f1f0 != 0) {
                    r = self->f1f0(self, self->b211);
                }
                MapCursor_SetSuspended(0);
                self->f14 = 0;
                if (r == 0) {
                    UiObj_SetHitTestEnabled(self->map, 1);
                }
                st.w4 = 0x8000;
                if (self->map != 0) {
                    Map *mp = self->map;
                    w = mp->h9e * (mp->ha6 + mp->ha4) + (mp->ha8 + mp->ha2);
                } else {
                    w = 0;
                }
                st.w8 = w;
                func_ov011_02134a6c(self, &st);
            }
        }
        break;
    }
    case 13:
        switch (m->w4 - 0x8000) {
        case 0:
        case 3:
            func_ov011_02134a6c(self, m);
            break;
        case 4:
            PartyMenu_CycleDisplayedAbilityGroup(self);
            break;
        case 5:
            func_020e0c78(0x49, 0);
            func_020e0c78(0x20, 0);
            if (self->f12) {
                if (self->rec->f13) {
                    if (func_021116a0(PartyMenu_GetSelectedEntry(self), 0) != 0) {
                        self->f12 = 0;
                        self->f13 = 1;
                    }
                } else {
                    if (func_02111664(PartyMenu_GetSelectedEntry(self)) != 0) {
                        self->f12 = 0;
                        self->f13 = 1;
                    }
                }
            } else {
                if (func_02112928(self->w208, 0, 0) != 0) {
                    self->f12 = 1;
                    self->f13 = 1;
                }
            }
            if (self->f13) {
                Sound_PlayMenuEffect(0x10);
                self->b1fc = 6;
                UiObj_SetHitTestEnabled(self->map, 0);
            }
            break;
        case 1:
            if (self->f1e4 != 0) {
                r = self->f1e4(self, m);
                if (r == 2) {
                    if (HelpWindow_IsReady() != 0) {
                        HelpWindow_RequestClose();
                        self->b1fc = 6;
                    }
                    self->f14 = 1;
                    self->w1f4 = func_ov011_0213f1fc(self->h212, (u8 *)self + 0x1f8, 1, 0, 0);
                    UiObj_SetHitTestEnabled(self->map, 0);
                }
                return r;
            }
            return 1;
        case 2:
            func_020e0c78(0x49, 1);
            self->rec->f12 = 0;
            self->rec->f11 = self->f12;
            func_ov011_02134638(self);
            UiTextPanel_HideById(0x25);
            if (self->w20c != -1) {
                self->rec->f12 = 1;
                UiTextPanel_HideById(0x20);
                if (HelpWindow_IsReady() != 0) {
                    HelpWindow_RequestClose();
                    self->b1fc = 6;
                }
            }
            break;
        }
        break;
    case 4:
        if (self->map != 0) {
            HitRects_Unregister((u8 *)self + 0x88);
        }
        UiTextPanel_HideById(0x41);
        break;
    case 2:
        if (self->f1dc != 0) {
            self->f1dc(self);
        }
        func_ov011_0213471c(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
