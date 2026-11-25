#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u8 arr[20];
    u16 h20;
    u8 pad22;
    u8 b23;
    u16 h24;
    u8 b26;
    u8 b27;
} E;

typedef struct {
    u8 pad0[0x1c];
    u32 w1c;
    u32 w20;
    u8 pad24[0x1ec - 0x24];
    E e[1];
} G;

typedef struct {
    u32 pad[2];
    u32 w8;
} W;

extern G *gSaveMenu;
extern W *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *w, u32 v);
extern void UiNumber_SetValue(void *w, u32 a, u32 v);
extern void UiText_SetMessage(void *w, u32 s, u32 z);
extern void UiText_SetString(void *w, void *p, u32 z);
extern s32 func_020845d8(void);

u32 SaveMenu_UpdateSlotRow(u32 a, void *p, u32 c, u32 idx)
{
    G *g;
    W *w;
    u8 *s;
    W *w2;
    E *e;
    s32 i;

    w = UiElement_FindById(p, 0x5c);

    UiElement_SetVisibleWithChildren(w, 0);
    g = gSaveMenu;
    if (g->w1c == 0) {
        return 1;
    }
    e = &g->e[idx];
    if (e->w0 == 0) {
        if (g->w20 != idx) {
            w = UiElement_FindById(p, 0x2c);
            UiElement_SetVisibleWithChildren(w, 1);
            w = UiElement_FindById(p, 0x38);
            UiElement_SetVisibleWithChildren(w, 0);
        } else {
            w = UiElement_FindById(p, 0x2c);
            UiElement_SetVisibleWithChildren(w, 0);
            w = UiElement_FindById(p, 0x38);
            UiElement_SetVisibleWithChildren(w, 1);
        }
        w = UiElement_FindById(p, 0);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x16);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x44);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x46);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x49);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x4d);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x50);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x53);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x56);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x78);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x5a);
        w->w8 &= ~0x400000;
        w = UiElement_FindById(p, 0x5b);
        UiText_SetMessage(w, 0xcb8c, 0);
        w->w8 |= 0x400000;
        w = UiElement_FindById(p, 0x7a);
        w->w8 &= ~0x400000;
        w = UiElement_FindById(p, 0x7b);
        w->w8 &= ~0x400000;
    } else {
        if (g->w20 != idx) {
            w = UiElement_FindById(p, 0);
            UiElement_SetVisibleWithChildren(w, 1);
            w = UiElement_FindById(p, 0x16);
            UiElement_SetVisibleWithChildren(w, 0);
        } else {
            w = UiElement_FindById(p, 0);
            UiElement_SetVisibleWithChildren(w, 0);
            w = UiElement_FindById(p, 0x16);
            UiElement_SetVisibleWithChildren(w, 1);
        }
        w = UiElement_FindById(p, 0x2c);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x38);
        UiElement_SetVisibleWithChildren(w, 0);
        w = UiElement_FindById(p, 0x44);
        UiElement_SetVisibleWithChildren(w, 1);
        w = UiElement_FindById(p, 0x46);
        UiElement_SetVisibleWithChildren(w, 1);
        w = UiElement_FindById(p, 0x49);
        UiElement_SetVisibleWithChildren(w, 1);
        w = UiElement_FindById(p, 0x4d);
        UiElement_SetVisibleWithChildren(w, 1);
        w = UiElement_FindById(p, 0x50);
        UiElement_SetVisibleWithChildren(w, 1);
        w = UiElement_FindById(p, 0x53);
        UiElement_SetVisibleWithChildren(w, 1);
        w = UiElement_FindById(p, 0x56);
        UiElement_SetVisibleWithChildren(w, 1);
        w = UiElement_FindById(p, 0x78);
        if (e->h20 & 0x8000) {
            UiElement_SetVisibleWithChildren(w, 1);
        } else {
            UiElement_SetVisibleWithChildren(w, 0);
        }
        w = UiElement_FindById(p, 0x5a);
        w->w8 |= 0x400000;
        UiNumber_SetValue(UiElement_FindById(p, 0x49), 0, e->h24);
        UiNumber_SetValue(UiElement_FindById(p, 0x4d), 0, e->b26);
        UiNumber_SetValue(UiElement_FindById(p, 0x50), 0, e->b27);
        UiNumber_SetValue(UiElement_FindById(p, 0x53), 0, e->w4);
        UiNumber_SetValue(UiElement_FindById(p, 0x56), 0, e->w8);
        w2 = UiElement_FindById(p, 0x5a);
        i = 0;
        s = e->arr;
        goto cond;
    body:
        if (s[i] >= func_020845d8()) {
            s[i] = 2;
        }
        i++;
    cond:
        if (i < 20) goto body;
        e->arr[19] = 0;
        UiText_SetString(w2, e->arr, 0);
        UiNumber_SetValue(UiElement_FindById(p, 0x46), 0, e->b23);
        w = UiElement_FindById(p, 0x5b);
        w->w8 &= ~0x400000;
        w = UiElement_FindById(p, 0x7a);
        if ((e->h20 & 0xff) == 0) {
            w->w8 |= 0x400000;
        } else {
            w->w8 &= ~0x400000;
        }
        w = UiElement_FindById(p, 0x7b);
        if ((e->h20 & 0xff) == 1) {
            w->w8 |= 0x400000;
        } else {
            w->w8 &= ~0x400000;
        }
    }
    UiNumber_SetValue(UiElement_FindById(p, 0x44), 0, idx + 1);
    return 1;
}
