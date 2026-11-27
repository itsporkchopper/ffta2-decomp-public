#include "types.h"

typedef struct { u32 p0; u32 p4; u32 lo : 22; u32 fl : 1; u32 hi : 9; s16 c; s16 e; u16 w; u16 h; } Obj;
typedef struct { u16 v[8]; } T16;
typedef struct { u8 pad[4]; s16 f4; s16 f6; u16 f8; u16 fa; } R;
typedef struct { s32 v[4]; } Rect;

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[4];
    u8 sub24[0x88 - 0x24];
    Obj *a[8];
    Obj *b[8];
    Obj *f_c8;
    Obj *f_cc;
    void *f_d0;
    u8 sub_d4[0x218 - 0xd4];
    u32 f218;
} M;

extern const u16 gShopSellCategoryPanelTransitions[8];
extern u8 *gShop[];

extern u32 ItemMenu_GetSharedLayoutResource(void);
extern R *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void *UiElement_FindById(void *a, u32 b);
extern void HitRects_Init(void *a);
extern void UiObj_ConfigureTransitions(void *a, void *b);
extern void UiObj_ShowTree(void *a);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern u16 UiElement_GetLayoutRelativeX(void *a);
extern void HitRects_Add(void *a, void *b, u32 c);
extern void HitRects_SetEnabled(void *a, u32 b);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern u32 Stub_ReturnZero(void *a, u32 b);

#define SUB(m) ((void *)((u8 *)(m) + 0x24))

u32 Shop_HandleSellCategoryPanelMessage(M *m, u32 *p)
{
    switch (*p) {
    case 1: {
        R *r;
        T16 t;
        u32 q = ItemMenu_GetSharedLayoutResource();
        if (m == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(SUB(m), q, 0xc, m);
        }
        UiObj_SetRect(m, r->f4, r->f6, r->f8, r->fa);
        m->a[0] = UiElement_FindById(SUB(m), 0xf);
        m->b[0] = UiElement_FindById(SUB(m), 0x10);
        m->a[1] = UiElement_FindById(SUB(m), 0x12);
        m->b[1] = UiElement_FindById(SUB(m), 0x13);
        m->a[2] = UiElement_FindById(SUB(m), 0x15);
        m->b[2] = UiElement_FindById(SUB(m), 0x16);
        m->a[3] = UiElement_FindById(SUB(m), 0x18);
        m->b[3] = UiElement_FindById(SUB(m), 0x19);
        m->a[4] = UiElement_FindById(SUB(m), 0x1b);
        m->b[4] = UiElement_FindById(SUB(m), 0x1c);
        m->a[5] = UiElement_FindById(SUB(m), 0x1e);
        m->b[5] = UiElement_FindById(SUB(m), 0x1f);
        m->a[6] = UiElement_FindById(SUB(m), 0x21);
        m->b[6] = UiElement_FindById(SUB(m), 0x22);
        m->a[7] = UiElement_FindById(SUB(m), 0x24);
        m->b[7] = UiElement_FindById(SUB(m), 0x25);
        m->f_c8 = UiElement_FindById(SUB(m), 8);
        m->f_cc = UiElement_FindById(SUB(m), 9);
        m->f_d0 = UiElement_FindById(SUB(m), 0x26);
        HitRects_Init(m->sub_d4);
        m->f218 = 1;
        t = *(const T16 *)gShopSellCategoryPanelTransitions;
        UiObj_ConfigureTransitions(m, &t);
        UiObj_ShowTree(m);
        break;
    }
    case 8: {
        s32 i;
        Obj *a;
        Obj *b;
        u32 n = 0;
        u32 k;
        i = 7;
        goto c1;
b1:
        {
            a = m->a[i];
            b = m->b[i];
            if (gShop[1][0x1b0 + i] == 1) {
                a->fl = 0;
                b->fl = 0;
            } else {
                if (i == gShop[1][0x19e]) {
                    a->fl = 1;
                    b->fl = 0;
                    UiText_SetMessage(m->f_d0, (u16)(i + 0x46b5), 0);
                } else {
                    a->fl = 0;
                    b->fl = 1;
                }
                k = 7 - n;
                a->c = UiElement_GetLayoutRelativeX(m->a[k]);
                b->c = UiElement_GetLayoutRelativeX(m->b[k]);
                n = (u8)(n + 1);
            }
        }
        i--;
c1:
        if (i >= 0) goto b1;
        {
            u32 cnt = 0;
            Rect r;
            i = 0;
            goto c2;
b2:
            {
                if (gShop[1][0x1b0 + i] == 0) {
                    cnt = (u8)(cnt + 1);
                    if (m->f218 != 0) {
                        Obj *o = m->a[i];
                        r.v[0] = m->x + o->c;
                        r.v[1] = m->y + o->e;
                        r.v[2] = r.v[0] + o->w;
                        r.v[3] = r.v[1] + o->h;
                        HitRects_Add(m->sub_d4, &r, 4);
                    }
                }
            }
            i++;
c2:
            if (i < 8) goto b2;
            m->f218 = 0;
            if (cnt <= 1) {
                m->f_c8->fl = 0;
                m->f_cc->fl = 0;
            } else {
                m->f_c8->fl = 1;
                m->f_cc->fl = 1;
            }
        }
        break;
    }
    case 5:
        HitRects_SetEnabled(m->sub_d4, 1);
        HitRects_Register(m->sub_d4);
        break;
    case 4:
        HitRects_SetEnabled(m->sub_d4, 0);
        HitRects_Unregister(m->sub_d4);
        break;
    default:
        return Stub_ReturnZero(m, 0);
    }
    return 0;
}
