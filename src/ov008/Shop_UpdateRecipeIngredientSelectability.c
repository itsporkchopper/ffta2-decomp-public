#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u8 pad[4]; u16 f4; } H;
typedef struct { u32 f0; u32 *f4; s32 k[10]; } S30;

extern u8 *gShop;
extern u16 *ItemRecipe_GetData(u32 a);
extern void ItemSelect_SetItemSelectable(u32 a, u32 b, u32 c);

#define G gShop

void Shop_UpdateRecipeIngredientSelectability(u32 a)
{
    s32 i;
    s32 j;
    S30 *s;
    u16 *t;
    s32 v;
    s = (S30 *)((u8 *)(G + 0x334) + G[0x1715] * 0x30);
    i = 0;
    goto c1;
b1:
    ItemSelect_SetItemSelectable(a, *(u16 *)(G + 0x171a + i * 2), 0);
    i++;
c1:
    if (i < G[0x18b3]) goto b1;
    j = 0;
    goto c2;
b2:
    v = s->k[j];
    if (v != 1 && v != 2) goto n2;
    {
        switch (j) {
        case 0: t = ItemRecipe_GetData(((u16 *)s->f4)[2]); break;
        case 1: t = ItemRecipe_GetData(((u16 *)s->f4)[4]); break;
        case 2: t = ItemRecipe_GetData(((u16 *)s->f4)[6]); break;
        case 3: t = ItemRecipe_GetData(((u16 *)s->f4)[8]); break;
        case 4: t = ItemRecipe_GetData(((u16 *)s->f4)[10]); break;
        case 5: t = ItemRecipe_GetData(((u16 *)s->f4)[12]); break;
        case 6: t = ItemRecipe_GetData(((u16 *)s->f4)[14]); break;
        case 7: t = ItemRecipe_GetData(((u16 *)s->f4)[16]); break;
        case 8: t = ItemRecipe_GetData(((u16 *)s->f4)[18]); break;
        case 9: t = ItemRecipe_GetData(((u16 *)s->f4)[20]); break;
        }
        ItemSelect_SetItemSelectable(a, t[0], 1);
        ItemSelect_SetItemSelectable(a, t[1], 1);
        ItemSelect_SetItemSelectable(a, t[2], 1);
    }
n2:
    j++;
c2:
    if (j < 10) goto b2;
}
