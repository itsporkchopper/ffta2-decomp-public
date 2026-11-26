#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 pad8 : 22;
    u32 f22 : 1;
    u32 pad23 : 4;
    u32 f27 : 1;
    u32 pad28 : 4;
} O;

typedef struct {
    u8 pad[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} X;

typedef struct { O *o[5]; } R;

typedef struct {
    u8 pad[0x88];
    X *x88;
    u32 w8c;
    O *o90;
    O *o94;
    O *o98;
    R r[5];
} S;

extern u8 *gShop;
extern void UiText_SetMessage(O *o, u32 a, u32 b);
extern void UiElement_SetVisibleWithChildren(u32 a, u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Shop_GetRecipeSlotIndicatorGroup(u32 p, u32 i);

#define G gShop

#pragma opt_strength_reduction off
u32 Shop_DrawRecipeGroupRow(S *s, u32 a, u32 b, u32 idx)
{
    u8 arr[8];
    s32 i;
    u32 v;
    u32 k;
    u32 z;
    u32 p;
    u8 *q;
    u8 *e;

    q = G + 0x334;
    e = q + idx * 0x30;
    UiText_SetMessage(s->o90, (u16)(*(u16 *)(q + idx * 0x30) + 0x5dc0), 0);
    {u32 t = *(u16 *)(q + idx * 0x30); if (t == *(u16 *)(G + 0x18bc)) {
        s->o90->f27 = 1;
    } else {
        s->o90->f27 = 0;
    }}
    if (s->x88 == 0) {
        v = 0;
    } else {
        v = s->x88->h9e * (s->x88->ha6 + s->x88->ha4) + (s->x88->ha8 + s->x88->ha2);
    }
    if (idx == v) {
        s->o94->f22 = 1;
        s->o98->f22 = 0;
        UiElement_SetVisibleWithChildren(s->w8c, 1);
    } else {
        s->o94->f22 = 0;
        s->o98->f22 = 1;
        UiElement_SetVisibleWithChildren(s->w8c, 0);
    }
    p = *(u32 *)(e + 4);
    MI_CpuFill8(arr, 1, 5);
    z = i = 0;
    goto cond1;
body1:
    {
        switch (*(u32 *)(G + idx * 0x30 + i * 4 + 0x33c)) {
        case 0:
            break;
        case 1:
            k = Shop_GetRecipeSlotIndicatorGroup(p, (u8)i) - 1;
            if (arr[k] == 1 || !arr[k]) {
                arr[k] = 2;
            }
            break;
        case 2:
            k = Shop_GetRecipeSlotIndicatorGroup(p, (u8)i) - 1;
            arr[k] = 3;
            break;
        case 3:
            k = Shop_GetRecipeSlotIndicatorGroup(p, (u8)i) - 1;
            if (arr[k] == 1) {
                arr[k] = z;
            }
            break;
        }
    }
    i++;
cond1:
    if (i < 10) goto body1;
    i = 0;
    goto cond2;
body2:
    {
        R *r = &s->r[i];
        switch (arr[i]) {
        case 0:
            r->o[0]->f22 = 1; r->o[1]->f22 = 0; r->o[2]->f22 = 0; r->o[3]->f22 = 0; r->o[4]->f22 = 0;
            break;
        case 1:
            r->o[0]->f22 = 0; r->o[1]->f22 = 1; r->o[2]->f22 = 0; r->o[3]->f22 = 0; r->o[4]->f22 = 0;
            break;
        case 2:
            r->o[0]->f22 = 0; r->o[1]->f22 = 0; r->o[2]->f22 = 1; r->o[3]->f22 = 0; r->o[4]->f22 = 0;
            break;
        case 3:
            r->o[0]->f22 = 0; r->o[1]->f22 = 0; r->o[2]->f22 = 0; r->o[3]->f22 = 1; r->o[4]->f22 = 0;
            break;
        case 4:
            r->o[0]->f22 = 0; r->o[1]->f22 = 0; r->o[2]->f22 = 0; r->o[3]->f22 = 0; r->o[4]->f22 = 1;
            break;
        }
    }
    i++;
cond2:
    if (i < 5) goto body2;
    return 1;
}
#pragma opt_strength_reduction reset
