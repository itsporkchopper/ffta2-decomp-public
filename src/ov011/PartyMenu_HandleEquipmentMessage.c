#include "types.h"

typedef struct {
    void *o;
} P6;

typedef struct {
    u8 pad0[0x6c];
    P6 *p6c;
    u8 pad70[0x5ec - 0x70];
    u16 h5ec;
    u16 pad5ee;
    u8 pad5f0[8];
    u32 w5f8;
    u32 w5fc;
    u16 h600;
    u8 pad602[0x620 - 0x602];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 pad2 : 9;
    s32 b11 : 1;
    s32 pad12 : 1;
    s32 b13 : 1;
} Ctx;

typedef struct {
    u8 pad[0x7c];
    Ctx *ctx;
    s32 h;
    u32 h84;
    u32 w88;
    u32 lo : 16;
    u32 hi : 16;
    u32 w90;
    u8 pad94[4];
    u8 b98;
    u8 st;
    s8 b9a;
    u8 pad9b;
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
} Self;

extern s32 ItemInfo_GetDetailView(void);
extern void func_0210a748(s32);
extern void ItemMenu_RequestEquipmentList(void *, u8);
extern s32 func_0210a5f8(void *);
extern void ItemInfo_ShowItemComparison(u16);
extern s32 func_0210a758(void);
extern s32 func_0210ac14(void);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 ItemInfo_GetDetailTransitionState(void);
extern s32 UiObj_SendControlEvent(void *, s32, s32);
extern s32 func_020efb70(void *, u8);
extern s32 func_ov011_0213f1fc(s32, void *, s32, s32, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, s32, u32);
extern void Sound_PlayMenuEffect(s32);
extern s32 func_ov011_02133d18(Self *);
extern void func_ov011_02133d98(Self *);
extern void PartyMenu_PreviewStoredEquipmentItem(Self *);
extern void func_0210a6e4(s32);
extern void ItemInfo_ClearStatComparison(void);
extern void ItemInfo_RequestRefresh(void);
extern s32 func_021116a0(void *, s32);
extern void ItemInfo_SetComparisonItem(u16);
extern s32 func_02101b84(void);
extern void UiObj_HideTree(void *);
extern s32 func_0210aaf0(void);
extern void ItemInfo_ShowEquipment(s32);
extern s32 func_02112928(u16, s32, s32);
extern s32 Stub_ReturnZero(void *, s32);

s32 PartyMenu_HandleEquipmentMessage(Self *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        self->ctx = **(Ctx ***)(msg + 1);
        self->st = 0;
        break;
    case 3: {
        void *o;
        s32 r4;
        r4 = ItemInfo_GetDetailView();
        o = self->ctx->p6c->o;
        self->ctx->h600 = 0x14;
        self->st = 1;
        self->lo = 0;
        self->w88 = 9;
        self->f0 = 0;
        self->f2 = 0;
        self->h = -1;
        func_0210a748(0);
        ItemMenu_RequestEquipmentList(o, self->w90);
        self->f1 = self->ctx->b11;
        func_0210a5f8(&self->w88);
        if (r4 != 2) {
            ItemInfo_ShowItemComparison(self->lo);
        }
        break;
    }
    case 12:
        if (func_0210a758() != 0) {
            if (self->st == 1) {
                if (func_0210a5f8(0) == 3) {
                    if (func_0210ac14() == 0) {
                        u32 r4 = Pad_GetPressed();
                        if (Touch_GetFlags() & 2) {
                            if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                                r4 = 0x100;
                            }
                        }
                        if ((r4 & 0x100) && self->lo != 0) {
                            if (ItemInfo_GetDetailTransitionState() == 2 || self->f1) {
                                UiObj_SendControlEvent(self, 0x8005, 0);
                            }
                        } else if (r4 & 0x200) {
                            if (func_0210ac14() == 0) {
                                UiObj_SendControlEvent(self, 0x8004, 0);
                            }
                        }
                    }
                }
            }
        }
        break;
    case 8:
        switch (self->st) {
        case 1:
            switch (func_0210a5f8(&self->w88)) {
            case 2:
                func_0210a748(1);
                break;
            case 6:
                func_0210a748(0);
                self->st = 2;
                self->f2 = 1;
                break;
            case 7:
                if (func_020efb70(self->ctx->p6c->o, self->w90) != 0) {
                    self->h = func_ov011_0213f1fc(0xcb2a, &self->h84, 1, 1, 0);
                    Sound_PlayMenuEffect(0xb);
                    func_0210a748(0);
                    self->st = 4;
                } else {
                    func_ov011_02133d98(self);
                }
                break;
            case 8:
                self->h = func_ov011_0213f1fc(func_ov011_02133d18(self), &self->h84, 1, 1, 0);
                Sound_PlayMenuEffect(0xb);
                func_0210a748(0);
                self->st = 3;
                break;
            case 9:
                func_0210a748(0);
                func_0210a6e4(0);
                ItemInfo_ClearStatComparison();
                ItemInfo_RequestRefresh();
                if (self->f1) {
                    func_021116a0(self->ctx->p6c->o, 0);
                    self->f1 = 0;
                }
                break;
            case 10:
                ItemInfo_SetComparisonItem(self->lo);
                PartyMenu_PreviewStoredEquipmentItem(self);
                break;
            }
            break;
        case 2:
            if (func_02101b84() != 0) {
                if (self->f2) {
                    self->st = 0;
                    UiObj_HideTree(self);
                } else {
                    if (!self->f1) {
                        ItemInfo_RequestRefresh();
                        PartyMenu_PreviewStoredEquipmentItem(self);
                    }
                    func_0210a748(1);
                    self->st = 1;
                }
            }
            break;
        case 3:
            if (PartyMenu_PollWindowInput(&self->h, &self->b98, 0, self->h84) != 0) {
                func_0210a748(1);
                self->st = 1;
            }
            break;
        case 4:
            if (PartyMenu_PollWindowInput(&self->h, &self->b98, 0, self->h84) != 0) {
                if (self->b98 == 0) {
                    func_ov011_02133d98(self);
                } else {
                    func_0210a748(1);
                    self->st = 1;
                }
            }
            break;
        case 5:
            if (func_0210aaf0() != 0) {
                if (self->b9a > 0) {
                    self->b9a--;
                } else {
                    func_0210a6e4(0);
                    ItemInfo_ClearStatComparison();
                    ItemInfo_RequestRefresh();
                    self->st = 1;
                }
            }
            break;
        }
        break;
    case 13:
        switch (msg[1]) {
        case 0x8005:
            ItemInfo_ShowEquipment((s8)(u8)self->w90);
            Sound_PlayMenuEffect(8);
            self->ctx->w5f8 = self->lo;
            self->ctx->w5fc = self->ctx->h5ec;
            self->ctx->h600 = 0xd;
            func_0210a748(0);
            func_0210a6e4(1);
            self->ctx->b13 = 1;
            break;
        case 0x8004:
            if (self->f1) {
                if (func_021116a0(self->ctx->p6c->o, 0) != 0) {
                    self->f1 = 0;
                    self->f0 = 1;
                }
            } else {
                func_0210a5f8(&self->w88);
                if (func_02112928(self->lo, 0, 0) != 0) {
                    self->f1 = 1;
                    self->f0 = 1;
                }
            }
            if (self->f0) {
                Sound_PlayMenuEffect(0x10);
                self->st = 2;
                func_0210a748(0);
            }
            break;
        }
        break;
    case 6:
        self->ctx->b11 = self->f1;
        self->st = 0;
        self->ctx->b1 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
