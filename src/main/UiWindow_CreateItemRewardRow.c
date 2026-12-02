#include "types.h"
extern void *UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void UiWindow_HandleItemRewardRowMessage(void);
void *UiWindow_CreateItemRewardRow(u8 rowIndex, u16 itemId, u32 itemIconTexture, u32 layoutResource)
{
    struct { u8 rowIndex; u16 itemId; u32 itemIconTexture; u32 layoutResource; u32 fc; void *parametersAddress; u32 f14; } rowParameters;
    rowParameters.rowIndex = rowIndex;
    rowParameters.itemId = itemId;
    rowParameters.itemIconTexture = itemIconTexture;
    rowParameters.layoutResource = layoutResource;
    rowParameters.parametersAddress = &rowParameters;
    return UiObj_Create(0, 0x110, UiWindow_HandleItemRewardRowMessage, &rowParameters.fc);
}
