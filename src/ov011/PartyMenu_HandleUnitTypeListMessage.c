#pragma opt_propagation off
#include "types.h"

struct Self;

typedef struct {
    u8 pad0[0xc4];
    u32 pad : 5;
    u32 f5 : 1;
} Obj7;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} Inner;

typedef struct {
    Inner *p0;
    u8 pad4[0xc8 - 4];
    struct Self *wc8;
} Wrap;

typedef struct Self {
    u8 pad0[0x7c];
    Obj7 *o7c;
    u32 w80;
    Wrap *w84;
    u8 x88[0x1dc - 0x88];
    void (*f1dc)(struct Self *);
    u32 w1e0;
    s32 (*f1e4)(struct Self *, u32 *);
    void (*f1e8)(struct Self *);
    u8 pad1ec[0x1fc - 0x1ec];
    s8 b1fc;
    s8 b1fd;
    u8 pad1fe[2];
    u16 h200;
} Self;

extern void PartyMenu_InitConfiguredWindow(Self *, u32 *);
extern void func_ov011_021348c8(Self *, u32 *);
extern void PartyMenu_UpdateAuxiliaryItemPanels(Self *);
extern void PartyMenu_CleanupConfiguredWindow(Self *, u32 *);
extern s32 func_ov011_02134a6c(Self *, u32 *);
extern void func_ov011_02134638(Self *);
extern void PartyMenu_FreeWindowStorage(Self *);
extern s32 func_ov011_0213ea98(Wrap *, u16);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiList_HandleInput(void *, s32, s32, s32, s32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(void *, s32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void ItemInfo_ClearStatComparison(void);
extern s32 Stub_ReturnZero(Self *, s32);

s32 PartyMenu_HandleUnitTypeListMessage(Self *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        break;
    case 3:
        func_ov011_021348c8(self, msg);
        break;
    case 5:
        if (self->o7c != 0) {
            HitRects_Register(self->x88);
        }
        break;
    case 4:
        if (self->o7c != 0) {
            HitRects_Unregister(self->x88);
        }
        PartyMenu_UpdateAuxiliaryItemPanels(self);
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(self, msg);
        break;
    case 12: {
        s32 a = Pad_GetPressed();
        s32 b = Pad_GetRepeat();
        s32 c = Pad_GetHeld();
        s32 d = Touch_GetFlags();
        if (d & 2) {
            if (UiTextPanel_GetTouchStateById(0x20) == 3) {
                a = 0x800;
            }
        }
        if (UiList_HandleInput(self->o7c, a, b, c, d) == 0) {
            if (a & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(self->o7c, 0x8003);
            }
            if (b & 0x300) {
                self->h200 = b;
                UiList_SendIndexedControlEvent(self->o7c, 0x8004);
            }
        }
        break;
    }
    case 8: {
        s32 v;
        v = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (v = 0, 1);
        if (self->o7c != 0) {
            self->o7c->f5 = v;
        }
        if (self->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->b1fc = 0;
            }
            if (self->b1fc == 0) {
                UiObj_SetHitTestEnabled(self->o7c, 1);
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
            if (self->f1e4 == 0) {
                return 1;
            }
            return self->f1e4(self, msg);
        case 2:
            ItemInfo_ClearStatComparison();
            func_ov011_02134638(self);
            break;
        case 4:
            if (func_ov011_0213ea98(self->w84, self->h200) == 0x11) {
                self->w84->p0->w8 = 0x15;
                self->w84->wc8 = self;
                if (self->f1e8 != 0) {
                    self->f1e8(self);
                }
                self->b1fd = func_ov011_02134a6c(self, msg);
                self->b1fc = 0;
                if (self->b1fd == 0) {
                    UiObj_SetHitTestEnabled(self->o7c, 0);
                }
            }
            break;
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
