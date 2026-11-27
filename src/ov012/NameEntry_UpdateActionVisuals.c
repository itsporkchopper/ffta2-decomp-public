#include "types.h"

typedef struct { u16 h[4]; } Ent;
typedef struct {
    u8 n;
    u8 pad[3];
    Ent e[2];
    u8 pad2[0x14 - 4 - 16];
} Row;
typedef struct { u16 h[10]; } H;
typedef struct O {
    u8 pad0[0x24];
    u8 sub[0x85 - 0x24];
    u8 b85;
    u8 pad1[2];
    s32 w88;
    u32 w8c;
    s32 f0 : 1;
    s32 fpad : 31;
} O;

extern H gNameEntryFirstActionHiddenElementId[];
extern Row gNameEntryFirstActionVisualVariantCount[];
extern u8 *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(u8 *, u32);

#pragma opt_strength_reduction off
void NameEntry_UpdateActionVisuals(O *o)
{
    s32 i;
    UiElement_SetVisibleWithChildren(UiElement_FindById(o->sub, 0), 0);
    i = 0;
    goto cond;
body:
    {
        u16 *p;
        u8 *c;
        UiElement_SetVisibleWithChildren(UiElement_FindById(o->sub, gNameEntryFirstActionHiddenElementId[i].h[0]), 0);
        if (o->b85 < gNameEntryFirstActionVisualVariantCount[i].n) {
            p = gNameEntryFirstActionVisualVariantCount[i].e[o->b85].h;
        } else {
            p = ((Row *)((u8 *)gNameEntryFirstActionVisualVariantCount + i * 0x14))->e[gNameEntryFirstActionVisualVariantCount[i].n - 1].h;
        }
        if (o->w8c & (1 << i)) p += 2;
        c = UiElement_FindById(o->sub, (!o->f0 && i == o->w88) ? p[1] : p[0]);
        *(u32 *)(c + 8) |= 0x400000;
        i++;
    }
cond:
    if (i < 2) goto body;
}
#pragma opt_strength_reduction reset
