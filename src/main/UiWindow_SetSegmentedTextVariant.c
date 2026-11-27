#include "types.h"
typedef struct { u32 pad[2]; u32 f8; } E;
typedef struct { u8 pad[0x80]; u8 b80; u8 pad2[0x33]; s32 fb4; } O;
extern struct { u8 pad[0x42]; u16 h[6]; } data_0211b594;
extern E *UiElement_FindById(void *p, u32 id);
extern void UiElement_SetVisibleWithChildren(E *e, u32 v);
extern void UiText_SetPaletteIndex(E *e, u8 v);
extern void UiText_SetString(E *e, u32 a, u32 b);
extern u32 Text_GetNextSegment(u32 a);
void UiWindow_SetSegmentedTextVariant(O *o, u32 a, u32 idx)
{
    s32 flag = 0;
    s32 i;
    u32 sel;
    E *ob1, *ob2, *e, *e2;
    u16 t[6];
    u32 x, y;
    ob1 = UiElement_FindById((u8 *)o + 0x24, 0);
    ob2 = UiElement_FindById((u8 *)o + 0x24, 0x12);
    t[0] = data_0211b594.h[0];
    t[1] = data_0211b594.h[1];
    t[2] = data_0211b594.h[2];
    t[3] = data_0211b594.h[3];
    t[4] = data_0211b594.h[4];
    t[5] = data_0211b594.h[5];
    sel = 0;
    if (o->b80 != 0x85) return;
    switch (idx) {
    case 0: flag = 1; sel = 0x23; break;
    case 1: flag = 1; sel = 0x26; break;
    case 2: flag = 1; sel = 0x29; break;
    case 3: sel = 0x2c; break;
    case 4: sel = 0x2f; break;
    case 5: sel = 0x32; break;
    }
    i = 0;
    goto c;
b:
    {
        u32 id = t[i];
        e = UiElement_FindById((u8 *)o + 0x24, id);
        if (sel == id) UiElement_SetVisibleWithChildren(e, 1);
        else UiElement_SetVisibleWithChildren(e, 0);
        i++;
    }
c:
    if (i < 6) goto b;
    if (flag != 0) {
        UiElement_SetVisibleWithChildren(ob2, 0);
        UiElement_SetVisibleWithChildren(ob1, 1);
    } else {
        UiElement_SetVisibleWithChildren(ob2, 1);
        UiElement_SetVisibleWithChildren(ob1, 0);
    }
    o->fb4 = flag;
    if (a != 0) {
        u32 k = flag != 0 ? 0x12 : 0x13;
        e = UiElement_FindById((u8 *)o + 0x24, 0x35);
        UiText_SetPaletteIndex(e, k);
        UiText_SetString(e, a, 0);
        e->f8 |= 0x400000;
        e2 = UiElement_FindById((u8 *)o + 0x24, 0x36);
        x = Text_GetNextSegment(a);
        UiText_SetPaletteIndex(e2, k);
        UiText_SetString(e2, x, 0);
        e2->f8 |= 0x400000;
        e2 = UiElement_FindById((u8 *)o + 0x24, 0x37);
        y = Text_GetNextSegment(x);
        UiText_SetPaletteIndex(e2, k);
        UiText_SetString(e2, y, 0);
        e2->f8 |= 0x400000;
        e2 = UiElement_FindById((u8 *)o + 0x24, 0x38);
        UiText_SetPaletteIndex(e2, k);
        UiText_SetString(e2, 0, 0);
        e2->f8 |= 0x400000;
    } else {
        e = UiElement_FindById((u8 *)o + 0x24, 0x35);
        UiText_SetString(e, 0, 0);
        e->f8 &= ~0x400000;
        e = UiElement_FindById((u8 *)o + 0x24, 0x36);
        UiText_SetString(e, 0, 0);
        e->f8 &= ~0x400000;
        e = UiElement_FindById((u8 *)o + 0x24, 0x37);
        UiText_SetString(e, 0, 0);
        e->f8 &= ~0x400000;
        e = UiElement_FindById((u8 *)o + 0x24, 0x38);
        UiText_SetString(e, 0, 0);
        e->f8 &= ~0x400000;
    }
}
