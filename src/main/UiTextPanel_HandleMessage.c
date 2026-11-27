#include "types.h"

typedef struct Rec {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
} Rec;

typedef struct Obj {
    u8 pad0[0x24];
    u8 f24[0x58];
    u32 f7c;
    u8 f80;
    u8 f81;
    u16 f82;
    u16 f84;
    s8 f86;
    u8 f87;
    u32 f88_a : 8;
    u32 f88_b : 8;
    s32 f88_16 : 1;
    s32 f88_17 : 1;
    s32 f88_18 : 1;
    s32 f88_19 : 1;
    s32 f88_20 : 1;
    s32 f88_21 : 1;
} Obj;

typedef struct Msg {
    s32 f0;
    s32 f4;
    s32 f8;
} Msg;

extern void *gUiWindowSharedHelpLayoutResource;
extern const u8 gUiTextPanelNonzeroSelectorTransitionPreset[];
extern const u8 gUiTextPanelZeroSelectorTransitionPreset[];

extern Rec *UiElements_BuildFromLayout(void *p, void *g, s32 n, Obj *o);
extern void *UiElement_FindById(void *p, s32 n);
extern void UiImage_SetPaletteIndex(void *p, s32 v);
extern void UiObj_ConfigureTransitions(Obj *o, const void *t);
extern void UiObj_SetRect(Obj *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_SetDrawPriority(Obj *o, s32 a);
extern s32 Stub_ReturnZero(Obj *o, s32 a);
extern void UiTextPanel_ClearText(Obj *o);
extern void UiTextPanel_GetBounds(Obj *o, void *buf);
extern void HitRects_Init(void *p);
extern void HitRects_Add(void *p, void *q, s32 n);
extern void HitRects_Register(void *p);
extern void HitRects_Unregister(void *p);

s32 UiTextPanel_HandleMessage(Obj *self, Msg *msg)
{
    Rec *r;
    void *h;
    u32 buf[4];
    void *g;
    s32 n;

    switch (msg->f0) {
    case 1:
        n = msg->f8;
        g = gUiWindowSharedHelpLayoutResource;
        if (self == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(self->f24, g, n, self);
        }
        self->f7c = 0;
        self->f80 = 0;
        self->f81 = 0;
        self->f82 = 0;
        self->f86 = msg->f4;
        self->f84 = msg->f8;
        *(u32 *)((u8 *)self + 0x88) = 0;
        self->f88_a = 0;
        self->f88_21 = 1;
        if (self->f84 == 0xb) self->f88_19 = 1;
        self->f88_17 = 1;
        UiTextPanel_ClearText(self);
        UiObj_SetDrawPriority(self, 0x5a);
        UiObj_SetRect(self, r->f4, r->f6, r->f8, r->fa);
        break;
    case 3:
        if (self->f86 != 0) {
            UiObj_ConfigureTransitions(self, gUiTextPanelNonzeroSelectorTransitionPreset);
        } else {
            UiObj_ConfigureTransitions(self, gUiTextPanelZeroSelectorTransitionPreset);
        }
        if (self->f7c & 0x80) UiObj_ConfigureTransitions(self, 0);
        self->f80 = 1;
        break;
    case 5:
        UiTextPanel_GetBounds(self, buf);
        HitRects_Init((u8 *)self + 0x8c);
        HitRects_Add((u8 *)self + 0x8c, buf, 1);
        HitRects_Register((u8 *)self + 0x8c);
        self->f88_16 = 1;
        self->f80 = 2;
        break;
    case 8:
        if (self->f88_21 == 0) break;
        switch (self->f88_a) {
        case 1:
            h = UiElement_FindById(self->f24, 0);
            UiImage_SetPaletteIndex(h, 3);
            h = UiElement_FindById(self->f24, 1);
            UiImage_SetPaletteIndex(h, 3);
            self->f88_a = 2;
            self->f88_b = 0;
            break;
        case 2:
            self->f88_b = self->f88_b + 1;
            if (self->f88_b >= 4) {
                h = UiElement_FindById(self->f24, 0);
                UiImage_SetPaletteIndex(h, self->f87);
                h = UiElement_FindById(self->f24, 1);
                UiImage_SetPaletteIndex(h, self->f87);
                self->f88_a = 0;
                self->f88_b = 0;
            }
            break;
        }
        break;
    case 4:
        HitRects_Unregister((u8 *)self + 0x8c);
        self->f80 = 3;
        break;
    case 6:
        UiTextPanel_ClearText(self);
        self->f88_17 = 1;
        self->f88_18 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
