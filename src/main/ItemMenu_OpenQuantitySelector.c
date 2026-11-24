#include "types.h"
#pragma opt_propagation off
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *quantitySelector; u8 pollCount; } G;
extern G data_02132410;
extern void *UiObj_Create(void *p, s32 size, void *fn, void *src);
extern void ItemMenu_HandleQuantitySelectorEvent(void);
typedef struct { u32 x; u32 itemId; u32 iconRow; } S;
void ItemMenu_OpenQuantitySelector(u32 itemId, u32 iconRow)
{
    S initArgs; G *control; u32 z;
    z = 0;
    control = &data_02132410;
    initArgs.itemId = itemId;
    initArgs.iconRow = iconRow;
    control->pollCount = z;
    data_02132410.quantitySelector = UiObj_Create((void *)z, 0x1c4, ItemMenu_HandleQuantitySelectorEvent, &initArgs);
}
