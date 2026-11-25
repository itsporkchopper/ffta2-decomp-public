#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 w18;
    u8 pad1c[0xec - 0x1c];
    u32 wec;
    u32 wf0;
    u32 wf4;
    u32 wf8;
    u32 wfc;
    u32 w100;
    u32 w104;
    u32 w108;
} G;

typedef struct {
    u32 pad[2];
    u32 w8;
    s16 hc;
    s16 he;
    u16 h10;
    u16 h12;
} W;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} R;

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad20[4];
    u8 sub[0x7c - 0x24];
    u8 w7c[1];
} O;

extern G *gTitle;
extern u16 data_ov010_02135728[];
#define SET(id, v) UiElement_SetVisibleWithChildren(UiElement_FindById(o->sub, id), v)
extern R *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ShowTree(void *a);
extern W *UiElement_FindById(void *a, u32 b);
extern void func_020afbc0(void *a, u32 b);
extern void UiElement_UpdateImagePolygonIds(void *a);
extern void func_020afd00(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u32 b);
extern void HitRects_Init(void *a);
extern void HitRects_Add(void *a, void *b, u32 c);
extern u32 Stub_ReturnZero(void *a, u32 b);

#pragma opt_lifetimes off
u32 Title_HandleMenuWindowMessage(O *o, u32 *b)
{
    s32 i;
    W *w;
    switch (*b) {
    case 1: {
        R *r;
        s32 rect[4];
        u32 v = gTitle->w18;
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(o->sub, v, 1, o);
        }
        UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
        HitRects_Init(o->w7c);
        i = 0;
        goto cond1;
    body1: {
            W *w = UiElement_FindById(o->sub, data_ov010_02135728[i]);
            func_020afd00(w, 1);
            rect[0] = o->x + w->hc;
            rect[1] = o->y + w->he;
            rect[2] = w->h10 + (o->x + w->hc);
            rect[3] = w->h12 + (o->y + w->he);
            HitRects_Add(o->w7c, rect, 1);
        }
        i++;
    cond1:
        if (i < 5) goto body1;
        UiObj_ShowTree(o);
        break;
    }
    case 8: {
        if (gTitle->wec == 0) {
            SET(1, 0);
            SET(3, 1);
            SET(5, 0);
            SET(0x25, 0);
        } else {
            SET(1, 1);
            SET(3, 0);
            SET(5, 0);
            SET(0x25, 0);
        }
        if (gTitle->wec == 1) {
            SET(0xb, 0);
            SET(0x11, 0);
            if (gTitle->wfc == 1) {
                SET(0xd, 1);
                SET(0x29, 0);
            } else {
                SET(0xd, 0);
                SET(0x29, 1);
            }
        } else {
            if (gTitle->wfc == 1) {
                SET(0xb, 1);
                SET(0x11, 0);
            } else {
                SET(0xb, 0);
                SET(0x11, 1);
            }
            SET(0xd, 0);
            SET(0x29, 0);
        }
        if (gTitle->wec == 2) {
            SET(0x14, 0);
            SET(0x1a, 0);
            if (gTitle->wf8 == 1) {
                SET(0x16, 1);
                SET(0x2d, 0);
            } else {
                SET(0x16, 0);
                SET(0x2d, 1);
            }
        } else {
            if (gTitle->wf8 == 1) {
                SET(0x14, 1);
                SET(0x1a, 0);
            } else {
                SET(0x14, 0);
                SET(0x1a, 1);
            }
            SET(0x16, 0);
            SET(0x2d, 0);
        }
        if (gTitle->wec == 3) {
            SET(0x1d, 0);
            SET(0x23, 0);
            if (gTitle->w100 == 1) {
                SET(0x1f, 1);
                SET(0x31, 0);
            } else {
                SET(0x1f, 0);
                SET(0x31, 1);
            }
        } else {
            if (gTitle->w100 == 1) {
                SET(0x1d, 1);
                SET(0x23, 0);
            } else {
                SET(0x1d, 0);
                SET(0x23, 1);
            }
            SET(0x1f, 0);
            SET(0x31, 0);
        }
        if (gTitle->wec == 4) {
            SET(0x3e, 0);
            SET(0x40, 1);
            SET(0x44, 0);
            SET(0x46, 0);
        } else {
            SET(0x3e, 1);
            SET(0x40, 0);
            SET(0x44, 0);
            SET(0x46, 0);
        }
        i = 0;
        goto cond8;
    body8: {
            w = UiElement_FindById(o->sub, data_ov010_02135728[i]);
            func_020afbc0(w, gTitle->w108 & 0xff);
            UiElement_UpdateImagePolygonIds(w);
        }
        i++;
    cond8:
        if (i < 5) goto body8;
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
