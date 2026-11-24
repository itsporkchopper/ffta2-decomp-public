#include "types.h"
typedef struct { u8 pad[0x1c1]; u8 quantity; } O;
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; O *quantitySelector; u8 b1c; } data_02132410;
void ItemMenu_SetQuantity(u8 quantity)
{
    if (data_02132410.quantitySelector != 0) {
        data_02132410.quantitySelector->quantity = quantity;
    }
}
