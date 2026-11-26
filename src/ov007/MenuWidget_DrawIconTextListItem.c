#include "types.h"
typedef struct {
    u32 pad0[2];
    u32 pad : 22;
    u32 f22 : 1;
} Ob;
typedef struct {
    u8 pad[0x87];
    u8 f87;
    u8 pad2[0x2e0 - 0x88];
    u8 f2e0[4];
    u8 pad3[0x2e8 - 0x2e4];
    u32 f2e8;
    s32 f0 : 1;
    s32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    s32 f6 : 1;
    u8 pad4[0x2f4 - 0x2f0];
    u8 f2f4[1];
} S;
typedef struct {
    u16 id;
    u8 mode;
    u8 v;
} Ent;
extern void *UiElement_FindById(void *a, u32 b);
extern void UiImage_QueueTextureUpload(void *a, u32 b, u32 c, u32 d);
extern void UiImage_SetPaletteIndex(void *a, u32 b);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern void UiNumber_UpdateDigitImages(void *a, u32 b, u32 c, u32 d, u32 e);

u32 MenuWidget_DrawIconTextListItem(S *a, void *b, u32 c, u32 d) {
    Ent *t;
    u32 e;
    u32 p9 = 0;
    u32 p10 = 0;
    Ob *o;
    if (!a->f1) {
        return 0;
    }
    if (a->f87 != 2) {
        return 0;
    }
    t = (Ent *)(a->f2f4 + d * 4);
    switch (t->mode) {
    case 0:
        e = 0;
        break;
    case 1:
        if (a->f0) {
            d--;
        }
        p9 = a->f2e8 + d * 0x80;
        p10 = a->f2e0[d];
        e = 1;
        break;
    }
    if (a->f6) {
        e = 0;
    }
    o = UiElement_FindById(b, 3);
    o->f22 = e;
    if (e) {
        UiImage_QueueTextureUpload(o, 0, p9, 0x80);
        UiImage_SetPaletteIndex(o, p10);
    }
    o = UiElement_FindById(b, 4);
    UiText_SetMessage(o, t->id, 0);
    if (a->f6) {
        o->f22 = 0;
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById(b, 5), e);
    if (e) {
        UiNumber_UpdateDigitImages(UiElement_FindById(b, 6), 0x18, 2, 0, t->v);
    }
    if (a->f6) {
        o = UiElement_FindById(b, 0);
        o->f22 = 0;
        o = UiElement_FindById(b, 1);
        o->f22 = 0;
        o = UiElement_FindById(b, 2);
        o->f22 = 0;
    }
    return 1;
}
