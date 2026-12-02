#include "types.h"

typedef struct { s32 limits[9]; } ShopSellCategoryBounds;
const ShopSellCategoryBounds gShopSellCategoryItemBounds = {{
    431, 459, 486, 507, 540, 574, 596, 614, 635,
}};

static inline u32 inr(u32 v)
{
    if (v >= 0x1af && v < 0x1af + 0xcc) {
        return 1;
    }
    return 0;
}

u32 Shop_IsItemInSellCategory(u32 v, s32 sel)
{
    ShopSellCategoryBounds shopSellCategoryItemBounds = gShopSellCategoryItemBounds;
    if (inr(v) == 0) {
        return 0;
    }
    if ((s32)v >= shopSellCategoryItemBounds.limits[sel] && (s32)v < shopSellCategoryItemBounds.limits[sel + 1]) {
        return 1;
    }
    return 0;
}
