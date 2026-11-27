#include "types.h"
typedef struct { u16 h0; u8 b2; u8 b3; } E;
typedef struct { u32 pad : 22; u32 f : 1; u32 pad2 : 9; } F;
typedef struct { u8 pad[0x88]; E e[1]; } O;
typedef struct { u32 a, b; u32 f8; } X;
extern X *UiElement_FindById(void *a, s32 b);
extern void UiImage_QueueTextureUpload(void *a, u32 b, void *c, s32 d);
extern void UiImage_SetPaletteIndex(void *a, u32 b);
extern void UiText_SetMessage(void *a, u32 b, s32 c);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern void UiNumber_SetValue(void *a, u32 b, u32 c);
s32 UiWindow_DrawEntryResultsListRow(O *o, void *p, s32 unused, s32 idx)
{
    E *e = &o->e[idx];
    u32 on;
    u8 *src;
    u32 w;
    X *x;
    void *y;
    w = (u32)(src = 0);
    switch (e->b2) {
    case 0:
        on = 0;
        break;
    case 1:
        on = 1;
        if (((struct { s32 pad : 1; s32 f : 1; s32 pad2 : 30; } *)((u8 *)o + 0xd8))->f != 0) idx--;
        w = *((u8 *)o + idx + 0xba);
        src = (u8 *)*(u32 *)((u8 *)o + 0xc0) + (idx << 7);
        break;
    }
    x = UiElement_FindById(p, 3);
    x->f8 = (x->f8 & ~0x400000) | ((on & 1) << 22);
    if (on != 0) {
        UiImage_QueueTextureUpload(x, 0, src, 0x80);
        UiImage_SetPaletteIndex(x, w);
    }
    UiText_SetMessage(UiElement_FindById(p, 4), e->h0, 0);
    y = UiElement_FindById(p, 5);
    UiElement_SetVisibleWithChildren(y, on);
    if (on != 0) UiNumber_SetValue(y, 0, e->b3);
    return 1;
}
