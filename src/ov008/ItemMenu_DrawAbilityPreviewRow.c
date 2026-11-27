#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 a : 8;
    u32 b : 8;
    s32 c : 1;
    s32 e : 1;
    s32 d : 1;
} E;

typedef struct {
    u8 buf[0x200];
    u8 f200;
    u8 pad[3];
    s32 f204 : 1;
} S;

typedef struct {
    u8 pad[8];
    u32 f8;
} X;

typedef struct {
    u8 pad[8];
    u32 : 22;
    s32 f : 1;
} Y;

typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u8 *f80;
    u32 f84;
    u32 f88;
} O;

extern void UiList_UpdateSelectedRowMarker(u32 a, u32 b, u32 c);
extern X *UiElement_FindById(u32 a, u32 b);
extern void UiText_SetString(void *p, u32 a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *p, u8 a);
extern u32 AbilityProgress_GetDisplayValue(u32 a);
extern void UiNumber_SetValue(void *p, u32 a, u32 b);
extern void UiElement_SetAssociatedImageWidthPercent(void *p, u32 a);
extern void UiImage_SetTexture(void *p, u32 a);
extern void UiImage_QueueTextureUpload(void *p, u32 a, void *b, u32 c);
extern void UiImage_SetPaletteIndex(void *p, u32 a);

u32 ItemMenu_DrawAbilityPreviewRow(O *o, u32 a1, u32 a2, u32 n)
{
    X *x;
    X *p;
    E *e;
    S *s;
    u32 r7;
    u32 r8 = a1;

    e = &((E *)(o->f80 + 0x6a0))[n + 1];
    s = &((S *)(o->f80 + 0x88))[n];
    r7 = e->d;
    if (e->c != 0) {
        r7 = 0;
    }
    UiList_UpdateSelectedRowMarker(o->f7c, a2, n);
    UiText_SetString(UiElement_FindById(r8, 0xc), e->f0, 0);
    x = UiElement_FindById(r8, 0xd);
    UiElement_SetVisibleWithChildren(x, r7);
    if (r7 != 0) {
        UiNumber_SetValue(x, 0, AbilityProgress_GetDisplayValue(e->a));
    }
    x = UiElement_FindById(r8, 5);
    UiElement_SetVisibleWithChildren(x, r7);
    if (r7 != 0) {
        UiElement_SetAssociatedImageWidthPercent(x, e->b);
    }
    x = UiElement_FindById(r8, 0x11);
    if (s->f204 != 0) {
        UiImage_SetTexture(x, o->f88);
        UiImage_QueueTextureUpload(x, 0, s, 0x200);
        s->f204 = 0;
    }
    UiImage_SetPaletteIndex(x, s->f200);
    x->f8 |= 0x400000;
    p = UiElement_FindById(r8, 0x18);
    ((Y *)p)->f = e->c;
    return 1;
}
