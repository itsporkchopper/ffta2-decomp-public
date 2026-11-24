#include "types.h"

typedef struct {
    u8 pad0[0x24];
    u8 f24[0x84 - 0x24];
    u8 f84;
    u8 pad2[3];
    u32 f88[8];
    u8 pad3[0xc8 - 0xa8];
    u32 fc8;
    u16 fcc;
} S;

typedef struct { u8 b0 : 1; } Fl;
typedef struct { u8 pad[0xa0c]; u16 **fa0c; } G;
typedef struct { u32 f0; u32 f4; G *f8; } H;

extern H data_02132410;
extern u32 UiElement_FindById(void *, u32);
extern void ItemMenu_FormatItemHelp(u32, u32 *, u32, void *, u32);

void ItemMenu_UpdateItemHelp(S *self)
{
    u32 p[4];
    u32 r2;
    if (((Fl *)&self->f84)->b0 == 0) return;
    self->f84 &= ~1;
    p[0] = UiElement_FindById(self->f24, 0xa);
    p[1] = UiElement_FindById(self->f24, 0xb);
    p[2] = UiElement_FindById(self->f24, 0xc);
    p[3] = UiElement_FindById(self->f24, 0xd);
    if (data_02132410.f8 != 0) {
        r2 = *(u16 *)data_02132410.f8->fa0c;
    } else {
        r2 = self->fcc;
    }
    ItemMenu_FormatItemHelp(self->fc8, p, r2, self->f88, 0x3e);
}
