#include "types.h"
#pragma opt_propagation off
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *quantitySelector; u8 pollCount; } G;
extern G gItemMenuControlStateStorage;
extern void *UiObj_Create(void *objectStorage, s32 size, void *handlerAddress, void *src);
extern void ItemMenu_HandleQuantitySelectorEvent(void);
typedef struct { u32 x; u32 itemId; u32 iconRow; } S;
void ItemMenu_OpenQuantitySelector(u32 itemId, u32 iconRow)
{
    S initArgs; G *control; u32 z;
    z = 0;
    control = &gItemMenuControlStateStorage;
    initArgs.itemId = itemId;
    initArgs.iconRow = iconRow;
    control->pollCount = z;
    gItemMenuControlStateStorage.quantitySelector = UiObj_Create((void *)z, 0x1c4, ItemMenu_HandleQuantitySelectorEvent, &initArgs);
}
