#include "types.h"
extern u8 *gAuction[];
extern u8 *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void UiObj_SetRect(void *self, s32 a, s32 b, u32 c, u32 d);
extern void *UiElement_FindById(void *a, s32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern void UiObj_ShowTree(void *self);
extern void UiObj_SetVisible(void *self, s32 a);
extern s32 Stub_ReturnZero(void *self, s32 a);

typedef struct {
    u8 pad0[0x24];
    u8 sub[0x47];
    u8 pad1[0x6b - 0x24 - 0x47];
    u8 f6b;
    u8 pad2[0x70 - 0x6c];
    u32 f70;
    u8 pad3[0x78 - 0x74];
    u32 f0 : 2;
    u32 bit2 : 1;
    u8 pad4[0x7c - 0x7c];
    s8 f7c;
    s8 f7d;
} T;

s32 Auction_HandleBlinkIndicatorMessage(T *self, s32 *msg)
{
    switch (*msg) {
    case 1: {
        u8 *r;
        u32 arg = *(u32 *)(gAuction[2] + 0x24);
        if (self == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(self->sub, arg, 1, self);
        }
        UiObj_SetRect(self, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 0xa));
        self->f7d = 0;
        self->f7c = 0;
        UiElement_SetVisibleWithChildren(UiElement_FindById(self->sub, 0), 1);
        UiElement_SetVisibleWithChildren(UiElement_FindById(self->sub, 7), 0);
        if (self != 0) self->f70 = 0x29cc;
        if (self != 0) self->f6b = 1;
        UiObj_ShowTree(self);
        UiObj_SetVisible(self, 0);
        break;
    }
    case 8:
        if (self->bit2) {
            if (self->f7c < 0x18) self->f7c = self->f7c + 1;
            if (self->f7c >= 0x18) {
                self->f7c = 0;
                self->f7d = self->f7d ^ 1;
            }
            { s8 fl; void *o = UiElement_FindById(self->sub, 0); switch (self->f7d) { default: fl = 0; break; case 0: fl = 1; }
            UiElement_SetVisibleWithChildren(o, fl); }
            UiElement_SetVisibleWithChildren(UiElement_FindById(self->sub, 7), self->f7d != 0);
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
