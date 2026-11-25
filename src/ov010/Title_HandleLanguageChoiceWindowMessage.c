#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 w18;
    u8 pad1c[0xf4 - 0x1c];
    u32 wf4;
    u8 padf8[0x108 - 0xf8];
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
#define BR(id) w = UiElement_FindById(o->sub, id); func_020afbc0(w, gTitle->w108 & 0xff); UiElement_UpdateImagePolygonIds(w)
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

u32 Title_HandleLanguageChoiceWindowMessage(O *o, u32 *b)
{
    switch (*b) {
    case 1: {
        R *r;
        u16 ids[3];
        s32 rect[4];
        s32 i;
        u32 v = gTitle->w18;
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(o->sub, v, 4, o);
        }
        ids[0] = data_ov010_02135728[7];
        ids[1] = data_ov010_02135728[8];
        ids[2] = data_ov010_02135728[9];
        SET(0xe, 0);
        SET(0x10, 0);
        UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
        HitRects_Init(o->w7c);
        i = 0;
        goto cond1;
    body1: {
            W *w = UiElement_FindById(o->sub, ids[i]);
            func_020afd00(w, 1);
            rect[0] = o->x + w->hc;
            rect[1] = o->y + w->he;
            rect[2] = w->h10 + (o->x + w->hc);
            rect[3] = w->h12 + (o->y + w->he);
            HitRects_Add(o->w7c, rect, 1);
        }
        i++;
    cond1:
        if (i < 3) goto body1;
        UiObj_ShowTree(o);
        break;
    }
    case 8: {
        W *w;
        if (gTitle->wf4 == 0) {
            SET(1, 0);
            SET(3, 1);
        } else {
            SET(1, 1);
            SET(3, 0);
        }
        if (gTitle->wf4 == 1) {
            SET(0x1b, 0);
            SET(0x1d, 1);
        } else {
            SET(0x1b, 1);
            SET(0x1d, 0);
        }
        if (gTitle->wf4 == 2) {
            SET(0x28, 0);
            SET(0x2a, 1);
        } else {
            SET(0x28, 1);
            SET(0x2a, 0);
        }
        BR(0);
        BR(0xd);
        BR(0x1a);
        BR(0x27);
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
