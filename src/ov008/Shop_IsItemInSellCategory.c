#include "types.h"

typedef struct { s32 a[9]; } T;
extern T gShopSellCategoryItemBounds;

static inline u32 inr(u32 v)
{
    if (v >= 0x1af && v < 0x1af + 0xcc) {
        return 1;
    }
    return 0;
}

u32 Shop_IsItemInSellCategory(u32 v, s32 sel)
{
    T t = gShopSellCategoryItemBounds;
    if (inr(v) == 0) {
        return 0;
    }
    if ((s32)v >= t.a[sel] && (s32)v < t.a[sel + 1]) {
        return 1;
    }
    return 0;
}
