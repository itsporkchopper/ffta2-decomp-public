#include "types.h"

typedef struct {
    u32 w0;
    s32 w4;
    u32 w8;
} Msg;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 id : 16;
    u32 rest : 16;
} Item;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9f[0xa2 - 0xa0];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 padaa[0xc4 - 0xaa];
    u32 pad0c4 : 5;
    u32 f5 : 1;
} Obj;

typedef struct {
    u8 pad0[0x5f4];
    u32 w5f4;
    u32 w5f8;
    u16 h5fc;
    u16 h5fe;
    u16 h600;
} Big;

typedef struct Self Self;
struct Self {
    u8 pad0[0x7c];
    Obj *o;
    u8 pad80[4];
    Big *p84;
    u8 x88[0x1dc - 0x88];
    s32 (*f1dc)(Self *);
    u8 pad1e0[4];
    s32 (*f1e4)(Self *, Msg *);
    u8 pad1e8[0x1fc - 0x1e8];
    s8 b1fc;
    u8 pad1fd[0x218 - 0x1fd];
    Item *p218;
    u32 w21c;
};

extern void PartyMenu_InitConfiguredWindow(Self *, Msg *);
extern void PartyMenu_RefreshConfiguredListWindow(Self *, Msg *);
extern void PartyMenu_CleanupConfiguredWindow(Self *, Msg *);
extern void PartyMenu_DispatchWindowCallback(Self *, Msg *);
extern void PartyMenu_BeginLinkedWindowHide(Self *);
extern s32 PartyMenu_FreeWindowStorage(Self *);
extern s32 Stub_ReturnZero(Self *, s32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiTextPanel_HideById(s32);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiList_HandleInput(Obj *, u32, u32, u32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(Obj *, s32);
extern s32 ItemInfo_GetDetailTransitionState(void);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(Obj *, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern void ItemInfo_ShowAbilityCategory(u32);
extern void ItemInfo_ShowEquipment(s32);

#pragma opt_propagation off
s32 PartyMenu_HandleAbilityGroupListMessage(Self *self, Msg *msg) {
    switch (msg->w0) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(self, msg);
        break;
    case 5:
        if (self->o != 0) {
            HitRects_Register(self->x88);
        }
        break;
    case 4:
        if (self->o != 0) {
            HitRects_Unregister(self->x88);
        }
        UiTextPanel_HideById(0x24);
        UiTextPanel_HideById(0x41);
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(self, msg);
        break;
    case 12: {
        u32 a = Pad_GetPressed();
        u32 b = Pad_GetRepeat();
        u32 c = Pad_GetHeld();
        u32 d = Touch_GetFlags();
        if (d & 2) {
            if (UiTextPanel_GetTouchStateById(0x41) == 3) {
                a = 2;
            } else if (UiTextPanel_GetTouchStateById(0x24) == 3) {
                a = 0x100;
            } else if (UiTextPanel_GetTouchStateById(0x20) == 3) {
                a = 0x800;
            }
        }
        if (UiList_HandleInput(self->o, a, b, c, d) == 0) {
            if (a & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(self->o, 0x8003);
            } else if (a & 0x100) {
                Obj *o = self->o;
                s32 idx;
                if (o == 0) {
                    idx = 0;
                } else {
                    idx = o->h9e * (o->ha6 + o->ha4) + (o->ha8 + o->ha2);
                }
                if (self->p218[idx].id != 0) {
                    if (ItemInfo_GetDetailTransitionState() == 2) {
                        UiList_SendIndexedControlEvent(self->o, 0x8004);
                    }
                }
            }
        }
        break;
    }
    case 8: {
        s32 v;
        Obj *o;
        v = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (v = 0, 1);
        o = self->o;
        if (o != 0) {
            o->f5 = v;
        }
        if (self->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->b1fc = 0;
            }
            if (self->b1fc == 0) {
                UiObj_SetHitTestEnabled(self->o, 1);
            }
        }
        break;
    }
    case 13:
        switch (msg->w4 - 0x8000) {
        case 0:
        case 3:
            PartyMenu_DispatchWindowCallback(self, msg);
            break;
        case 1:
            if (self->f1e4 == 0) {
                return 1;
            }
            return self->f1e4(self, msg);
        case 2:
            PartyMenu_BeginLinkedWindowHide(self);
            break;
        case 4: {
            s32 r = ItemInfo_GetDetailView();
            UiTextPanel_SetPaletteFlashEnabledById(0x24, 1);
            if (r == 1) {
                ItemInfo_ShowAbilityCategory(self->p218[msg->w8].id);
                Sound_PlayMenuEffect(8);
            } else if (r == 4) {
                ItemInfo_ShowEquipment(-1);
                Sound_PlayMenuEffect(8);
                self->p84->w5f4 = self->p218[msg->w8].id;
                self->p84->w5f8 = 0x65;
                self->p84->h600 = 0xf;
                self->w21c &= ~0x400;
                PartyMenu_BeginLinkedWindowHide(self);
            }
            break;
        }
        }
        break;
    case 2:
        if (self->f1dc != 0) {
            self->f1dc(self);
        }
        PartyMenu_FreeWindowStorage(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
