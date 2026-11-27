#include "types.h"

typedef struct ClanPubEntryHeaderAccess {
    u8 pad0[0x24];
    u8 elements[0x58];
    u8 f7c;
    u8 pad7d[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 pad80 : 27;
    u8 messageOffset;
    u8 entryIndex;
    u8 entryCount;
    u8 pad87;
    u32 cacheWasPresent;
    u32 layoutResource;
    u32 resourceLoadGroup;
} ClanPubEntryHeaderAccess;

typedef struct ClanPubEntryHeaderEvent {
    u32 type;
    u8 *data;
} ClanPubEntryHeaderEvent;

typedef struct MenuWidgetLayoutRectAccess {
    u8 pad0[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} MenuWidgetLayoutRectAccess;

typedef struct MenuWidgetTransitionWords { u16 v[8]; } MenuWidgetTransitionWords;

extern u32 gUiWindowSharedStatusLayoutResource;
extern u8 gClanPubEntryHeaderResourceLoadDescriptor[];
extern MenuWidgetTransitionWords gClanPubEntryHeaderTransitions;
extern u8 gClanPubEntryHeaderResourceName[];

extern u32 ResourceLoad_Start(void *a, u32 b, void *c);
extern MenuWidgetLayoutRectAccess *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void *UiElement_FindById(void *a, u32 b);
extern void UiNumber_SetValue(void *a, u32 b, u32 c);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiObj_SetRect(ClanPubEntryHeaderAccess *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ConfigureTransitions(ClanPubEntryHeaderAccess *a, void *b);
extern void UiObj_SetDrawPriority(ClanPubEntryHeaderAccess *a, u32 b);
extern void UiObj_ShowTree(ClanPubEntryHeaderAccess *a);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 a, void *b);
extern void UiWindow_CreateSharedWindows(u32 a);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiObj_HideTree(ClanPubEntryHeaderAccess *a);
extern void UiObj_Destroy(ClanPubEntryHeaderAccess *a);
extern void UiWindow_ReleaseSharedWindows(u32 a);
extern void ResourceLoad_RequestDestroy(u32 a);
extern u32 Stub_ReturnZero(ClanPubEntryHeaderAccess *a, u32 b);

u32 ClanPub_HandleEntryHeaderMessage(ClanPubEntryHeaderAccess *window, ClanPubEntryHeaderEvent *message)
{
    MenuWidgetLayoutRectAccess *layoutRect;
    MenuWidgetTransitionWords transitionWords;
    u8 *initArgs;
    u8 descriptorCount;
    u32 layoutResource;
    switch (message->type) {
    case 1:
        initArgs = message->data;
        window->f7c = 0x17;
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->messageOffset = initArgs[0];
        window->entryIndex = initArgs[1];
        window->entryCount = initArgs[2];
        window->layoutResource = *(u32 *)(initArgs + 4);
        window->cacheWasPresent = 0;
        descriptorCount = 1;
        if (gUiWindowSharedStatusLayoutResource != 0) {
            window->cacheWasPresent = 1;
            descriptorCount--;
        }
        window->resourceLoadGroup = ResourceLoad_Start(gClanPubEntryHeaderResourceLoadDescriptor, descriptorCount, window);
        break;
    case 7:
        layoutResource = window->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window->elements, layoutResource, 0x10, window);
        }
        UiNumber_SetValue(UiElement_FindById(window->elements, 0xd), 0, window->entryIndex + 1);
        UiNumber_SetValue(UiElement_FindById(window->elements, 0xf), 0, window->entryCount);
        UiText_SetMessage(UiElement_FindById(window->elements, 0xc), (u16)(window->messageOffset + 0xfa0), 0);
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        transitionWords = gClanPubEntryHeaderTransitions;
        UiObj_ConfigureTransitions(window, &transitionWords);
        UiObj_SetDrawPriority(window, 0x65);
        UiObj_ShowTree(window);
        if (window->cacheWasPresent == 0) {
            gUiWindowSharedStatusLayoutResource = ResourceLoad_GetFilePayloadByKey(window->resourceLoadGroup, gClanPubEntryHeaderResourceName);
        }
        UiWindow_CreateSharedWindows(0);
        UiTextPanel_SetGroupOffset(2, 0, 0x2c);
        break;
    case 5:
        window->b0 = 1;
        break;
    case 8:
        if (window->b1 != 0) {
            UiObj_HideTree(window);
            window->b1 = 0;
        }
        break;
    case 6:
        window->b3 = 1;
        if (window->b4 != 0) {
            UiObj_Destroy(window);
        }
        break;
    case 2:
        UiWindow_ReleaseSharedWindows(0);
        if (window->cacheWasPresent == 0) {
            gUiWindowSharedStatusLayoutResource = 0;
        }
        if (window->resourceLoadGroup != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadGroup);
            window->resourceLoadGroup = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
