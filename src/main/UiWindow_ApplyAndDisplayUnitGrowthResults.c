#pragma opt_lifetimes off
#include "types.h"
typedef struct { s32 b0 : 1; s32 b1 : 1; s32 rest : 30; } Fs;
typedef struct { u32 pad[2]; u32 f8; } El;
typedef struct { u16 h; u8 b; u8 pad; } E;
typedef struct { u8 pad[0x14]; u8 b14; } W;
typedef struct {
    u8 pad[0x80];
    W *f80;
    u8 pad84;
    u8 b85;
    u8 pad86;
    u8 b87;
    u16 h88;
    E e[3];
    u8 pad96[2];
    Fs f98;
} O;
extern El *UiElement_FindById(void *p, u32 id);
extern void UiElement_SetVisibleWithChildren(El *e, u32 v);
extern void UiNumber_SetValue(El *e, u32 a, u32 b);
extern u32 Unit_GetProperty(void *o, u32 a);
extern void UiText_SetMessage(El *e, u32 a, u32 b);
extern void Unit_AddGrowthProgress(void *o, u32 a);
void UiWindow_ApplyAndDisplayUnitGrowthResults(O *o)
{
    u8 *t;
    s32 j;
    u32 r5;
    s32 i;
    El *e;
    u32 r6;
    if (o->f98.b0 != 0) {
        W *w = o->f80;
        if (w->b14 < 0x14) w->b14++;
        e = UiElement_FindById((u8 *)o + 0x24, 0);
        i = 0;
        goto c;
    b:
        t = (u8 *)o + 0x8a;
        j = i + 1;
        o->e[i].h = j * 12;
        *(u16 *)(t + (i << 2)) += o->b85;
        o->e[i].b = (i + o->b85) % 3;
        i = j;
    c:
        if (i < 3) goto b;
    } else {
        e = UiElement_FindById((u8 *)o + 0x24, 8);
    }
    UiElement_SetVisibleWithChildren(e, 0);
    r5 = (u16)Unit_GetProperty(o->f80, 9);
    UiText_SetMessage(UiElement_FindById((u8 *)o + 0x24, 0x2a), r5, 0);
    UiNumber_SetValue(UiElement_FindById((u8 *)o + 0x24, 0x1a), 0, o->b87);
    if (o->f98.b1 != 0) {
        UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)o + 0x24, 0x1d), 0);
    } else {
        UiNumber_SetValue(UiElement_FindById((u8 *)o + 0x24, 0x36), 0, o->h88);
        e = UiElement_FindById((u8 *)o + 0x24, 0x1e);
        e->f8 &= ~0x400000;
        e = UiElement_FindById((u8 *)o + 0x24, 0x1f);
        e->f8 &= ~0x400000;
        e = UiElement_FindById((u8 *)o + 0x24, 0x20);
        e->f8 &= ~0x400000;
    }
    r6 = Unit_GetProperty(o->f80, 0xe) & 0xff;
    if (r6 > 0x63) r6 = 0x63;
    UiNumber_SetValue(UiElement_FindById((u8 *)o + 0x24, 0x22), 0, r6);
    Unit_AddGrowthProgress(o->f80, o->b87 + o->h88);
    r5 = Unit_GetProperty(o->f80, 0xe) & 0xff;
    if ((s32)r5 > (s32)r6) {
        if (r5 > 0x63) r5 = 0x63;
        UiNumber_SetValue(UiElement_FindById((u8 *)o + 0x24, 0x3a), 0, r5);
        e = UiElement_FindById((u8 *)o + 0x24, 0x26);
        e->f8 &= ~0x400000;
        e = UiElement_FindById((u8 *)o + 0x24, 0x27);
        e->f8 &= ~0x400000;
        *(u32 *)&o->f98 |= 4;
        return;
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)o + 0x24, 0x25), 0);
}
