#include "types.h"

typedef struct {
    u16 h[3];
} S;

extern S data_ov008_02139b60;
extern void Inventory_AdjustQuantity(u32 a, s32 b);

void Shop_RequestSelectedIngredientDecrements(void)
{
    if (data_ov008_02139b60.h[0] != 0) {
        Inventory_AdjustQuantity(data_ov008_02139b60.h[0], -1);
    }
    if (data_ov008_02139b60.h[1] != 0) {
        Inventory_AdjustQuantity(data_ov008_02139b60.h[1], -1);
    }
    if (data_ov008_02139b60.h[2] != 0) {
        Inventory_AdjustQuantity(data_ov008_02139b60.h[2], -1);
    }
}
