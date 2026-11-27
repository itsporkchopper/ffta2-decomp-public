#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u16 a, b; } Pt;

typedef struct { Pt p[4]; } L;

typedef struct {
    u8 pad[0x1c];
    s16 h1c;
    s16 h1e;
    u8 pad20[4];
    u8 f24[0x58];
    u8 b7c;
    u8 pad7d[3];
    u32 f80_0 : 1;
    s32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    s32 f80_4 : 1;
    u8 f84[0x1c8 - 0x84];
    u8 b1c8;
    u8 b1c9;
    u8 b1ca;
    u8 b1cb[8];
} O;

typedef struct {
    u32 f0;
    u32 f4;
} Msg;

typedef struct {
    u8 pad[4];
    u8 b4;
    u8 pad2[11];
} Row;

typedef struct {
    u16 h0;
    u16 h2;
    u8 pad[0xc];
} H;

typedef struct {
    u8 b0;
    u8 pad[3];
    H *f4;
    void *f8;
} A;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
    s16 hc;
    s16 he;
    u16 h10;
    u16 h12;
} Z;

typedef struct {
    u8 pad[8];
    u32 f8;
} E;

typedef struct { s32 x0, y0, x1, y1; } Rc;

extern const L gItemSelectCategoryPanelTransitionPreset;
extern const u8 gItemSelectFirstHiddenCategoryElementId[];
extern const u8 gItemSelectFirstSelectedTabElementId[];
extern const u8 gItemSelectCategoryTabElementIdTail[];

extern Z *UiElements_BuildFromLayout(void *a, void *b, s32 c, void *d);
extern E *UiElement_FindById(void *p, u32 id);
extern void UiObj_SetRect(void *o, s16 a, s16 b, s32 c, u16 d);
extern void UiElement_SetVisibleWithChildren(void *e, s32 v);
extern void HitRects_Init(void *p);
extern void UiImage_SetTextureRectIndex(void *e, u32 v);
extern void HitRects_Add(void *p, void *r, s32 n);
extern void ItemSelect_SetCategorySelection(void *o, u32 v);
extern void UiObj_ConfigureTransitions(void *o, void *p);
extern void UiObj_ShowTree(void *o);
extern void HitRects_Register(void *p);
extern void HitRects_Unregister(void *p);
extern void UiObj_Destroy(void *o);
extern void UiObj_HideTree(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 ItemSelect_HandleCategoryPanelMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1: {
        A *a;
        Z *z;
        Rc rc;
        L l;
        void *fp;
        u32 n16;
        s32 i;
        s32 n;
        s32 off;
        u8 v;
        u8 *cb;
        u32 tid;
        u32 id;
        E *e;
        a = (A *)m->f4;
        o->b7c = 0x14;
        fp = a->f8;
        if (o == 0) {
            z = 0;
        } else {
            z = UiElements_BuildFromLayout(o->f24, fp, 0xc, o);
        }
        UiObj_SetRect(o, z->h4, z->h6, z->h8, z->ha);
        i = 0;
        *(u32 *)((u8 *)o + 0x80) = i;
        o->b1c8 = a->b0;
        n16 = a->f4->h0;
        o->b1ca = n16;
        n = 8 - (n16 & 0xff);
        goto c1;
b1:
        UiElement_SetVisibleWithChildren(UiElement_FindById(o->f24, *(const u16 *)(gItemSelectFirstHiddenCategoryElementId + i * 6)), 0);
        i++;
c1:
        if (i < n) goto b1;
        HitRects_Init(o->f84);
        i = 0;
        goto c2;
b2:
        {
            H *rows;
            cb = o->b1cb;
            rows = ((volatile A *)a)->f4;
            off = (i + n) * 6;
            v = ((Row *)rows)[i].b4;
            tid = *(const volatile u16 *)(gItemSelectFirstSelectedTabElementId + off);
            cb[i] = v;
            { u32 k = 0x34; id = (u8)(k + (v - 1) * 2); }
            e = UiElement_FindById(o->f24, tid);
            UiImage_SetTextureRectIndex(e, id);
            {
                Z *zz = (Z *)e;
                rc.x0 = o->h1c + zz->hc;
                rc.y0 = o->h1e + zz->he;
                rc.x1 = rc.x0 + zz->h10;
                rc.y1 = rc.y0 + zz->h12;
            }
            HitRects_Add(o->f84, &rc, 4);
            UiImage_SetTextureRectIndex(UiElement_FindById(o->f24, *(const u16 *)(gItemSelectCategoryTabElementIdTail + off)), (u8)(id + 1));
            i++;
        }
c2:
        if (i < o->b1ca) goto b2;
        ItemSelect_SetCategorySelection(o, (u8)a->f4->h2);
        if (o->b1ca == 1) {
            UiElement_FindById(o->f24, 8)->f8 &= ~0x400000;
            UiElement_FindById(o->f24, 9)->f8 &= ~0x400000;
        }
        l = gItemSelectCategoryPanelTransitionPreset;
        UiObj_ConfigureTransitions(o, &l);
        UiObj_ShowTree(o);
        break;
    }
    case 5:
        HitRects_Register(o->f84);
        o->f80_0 = 1;
        break;
    case 8:
        if (o->f80_1) {
            UiObj_HideTree(o);
            o->f80_1 = 0;
        }
        break;
    case 4:
        HitRects_Unregister(o->f84);
        break;
    case 6:
        o->f80_3 = 1;
        if (o->f80_4) {
            UiObj_Destroy(o);
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
