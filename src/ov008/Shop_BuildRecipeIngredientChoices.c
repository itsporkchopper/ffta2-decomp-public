#include "types.h"
#pragma opt_lifetimes off

typedef struct { u8 pad[3]; s8 f3; } E;
typedef struct { u8 pad[4]; u16 f4; } H;
typedef struct { u8 pad[4]; u8 f4; } K;
typedef struct { H *h; u8 pad[0x2c]; } S30;

extern u8 *gShop;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u16 *ItemRecipe_GetData(u32 a);
extern K *SystemData_GetExtendedItemRecord(u32 a);
extern void ItemMenu_SortItemIds(void *p, u32 n);
extern void Shop_SortRecipeIngredientIds(u16 *o, u16 *i);

#define G gShop

void Shop_BuildRecipeIngredientChoices(void)
{
    u16 t[3];
    u16 *tp; s32 i; u32 n;
    MI_CpuFill8(G + 0x171a, 0, 0x198);
    G[0x18b3] = 0;
    Shop_SortRecipeIngredientIds(t, ItemRecipe_GetData(((S30 *)(G + 0x338))[G[0x1715]].h->f4));
    i = n = 0;
    G[0x18b6] = n;
    G[0x18b7] = n;
    G[0x18b8] = n;
    tp = t;
    goto c1;
b1:
    if (tp[i] != 0) {
        G[0x18b6 + n] = SystemData_GetExtendedItemRecord(tp[i])->f4;
        n = (u8)(n + 1);
    }
    i++;
c1:
    if (i < 3) goto b1;
    i = 0;
    goto c2;
b2:
    {
        K *k = SystemData_GetExtendedItemRecord(i + 0x1af);
        E *e = ((E **)(G + 4))[i];
        if (k->f4 == G[0x18b6 + G[0x18b5]] && e != 0 && e->f3 != 0) {
            *(u16 *)(G + 0x171a + G[0x18b3] * 2) = i + 0x1af;
            G[0x18b3]++;
        }
    }
    i++;
c2:
    if (i < 0xcc) goto b2;
    ItemMenu_SortItemIds(G + 0x171a, G[0x18b3]);
}

#pragma opt_lifetimes reset
