#include "types.h"

typedef struct Dst { u16 a; u16 b; u8 c; u8 d; } Dst;
typedef struct Ent { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } Ent;

extern Ent *UiElement_FindById(u8 *p, u32 n);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(u8 *a, u32 b);
extern void UiImage_QueueTextureUpload(Ent *e, u32 a, u8 *b, u32 c);
extern void UiImage_SetPaletteIndex(Ent *e, u32 a);
extern void UiText_SetMessage(Ent *e, u32 a, u32 b);

BOOL MenuWidget_DrawItemIconTextListItem(u8 *p, u8 *base, u32 unused, s32 idx)
{
    Dst *q;
    Ent *e;
    u32 on;

    if (*(u16 *)(p + 0x84) == 0xffff) {
        return 0;
    }
    q = (Dst *)(p + 0x88) + idx;
    switch (q->c) {
    case 0:
        on = 0;
        break;
    case 1:
        on = 1;
        break;
    }
    e = UiElement_FindById(base, 3);
    e->f = on;
    if (on) {
        u8 *o = *(u8 **)(p + 0xac);
        s32 k;
        u8 *d;
        u32 t;
        if (o == 0) {
            k = 0;
        } else {
            k = *(s16 *)(o + 0xa8) + *(s16 *)(o + 0xa2) + *(s16 *)(o + 0x9e) * *(s16 *)(o + 0xa6);
        }
        d = *(u8 **)(p + 0xa8) + (idx - k) * 0x80;
        t = (u8)ItemIcon_CopyTextureAndGetPaletteIndex(d, q->b);
        UiImage_QueueTextureUpload(e, 0, d, 0x80);
        UiImage_SetPaletteIndex(e, t);
    }
    UiText_SetMessage(UiElement_FindById(base, 4), q->a, 0);
    return 1;
}
