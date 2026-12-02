#include "ui_object.h"
typedef struct {
    UiObj base; u8 lifecycleState; u8 pad7d[3]; u16 h80; u16 waitFrames; u8 createdRowCount; u8 pad85[11]; u32 indicator; u8 rowWindows[0xc]; u32 layoutResource; u32 resourceLoadGroup;
} UiItemRewardListView;
typedef struct { u32 messageId; u32 *initArgs; } UiItemRewardListMessageView;
typedef struct {
    u8 type;
    u8 allocationHeapId;
    u8 padding02[2];
    u32 value;
} ResourceLoadDescriptor;

ResourceLoadDescriptor gUiWindowItemRewardListLoadDescriptors[4] = {
    {4, 0x05, {0, 0}, 0x2d},
    {11, 0xff, {0, 0}, 0x03},
    {8, 0xff, {0, 0}, 0x2f},
    {3, 0x05, {0, 0}, 0x0b},
};
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 ResourceLoad_Start(u32 descriptorAddress, u32 descriptorCount, u32 receiverAddress);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);
extern void UiWindow_SelectAndRequestItemRewards(UiItemRewardListView *listWindow);
extern void UiWindow_UpdateItemRewardList(UiItemRewardListView *listWindow);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(void *treeCursor);
extern s32 Stub_ReturnZero(void *object, s32 value);
s32 UiWindow_HandleItemRewardListMessage(UiItemRewardListView *object, UiItemRewardListMessageView *message)
{
    switch (message->messageId) {
    case 1:
        object->layoutResource = message->initArgs[0];
        object->h80 = 0;
        object->waitFrames = 0;
        object->createdRowCount = 0;
        object->indicator = 0;
        MI_CpuFill8(object->rowWindows, 0, 0xc);
        object->lifecycleState = 1;
        object->resourceLoadGroup = ResourceLoad_Start((u32)gUiWindowItemRewardListLoadDescriptors, 4, (u32)object);
        break;
    case 7:
        UiWindow_SelectAndRequestItemRewards(object);
        UiObj_SetRect(object, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(object);
        break;
    case 5:
        object->lifecycleState = 3;
        break;
    case 8:
        UiWindow_UpdateItemRewardList(object);
        break;
    case 6:
        object->lifecycleState = 6;
        break;
    case 2:
        if (object->resourceLoadGroup != 0) {
            ResourceLoad_RequestDestroy(object->resourceLoadGroup);
            object->resourceLoadGroup = 0;
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}

extern void *UiObj_Create(void *objectStorage, u32 size, u32 handlerAddress, void *initMessage);
void *UiWindow_CreateItemRewardList(u32 layoutResource)
{
    struct { u32 layoutResource; u32 f4; void *initArgs; u32 fc; } initStorage;
    initStorage.layoutResource = layoutResource;
    initStorage.initArgs = &initStorage;
    return UiObj_Create(0, 0xa8, (u32)UiWindow_HandleItemRewardListMessage, &initStorage.f4);
}
