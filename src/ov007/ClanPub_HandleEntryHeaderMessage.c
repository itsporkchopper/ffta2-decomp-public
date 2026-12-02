#include "ui_transition_preset.h"
#include "resource_load_descriptor.h"
#include "clan_pub.h"

typedef ClanPubEntryHeader ClanPubEntryHeaderAccess;

typedef struct ClanPubEntryHeaderEvent {
    u32 type;
    ClanPubEntryHeaderInitArgs *data;
} ClanPubEntryHeaderEvent;


extern u32 gUiWindowSharedStatusLayoutResource;
extern const ResourceLoadDescriptor gClanPubEntryHeaderResourceLoadDescriptor[1];
typedef struct {
    UiTransitionPreset transitions;
    u8 compositeModesByDisplayVariant[6];
    u8 reserved[2];
} ClanPubEntryHeaderPresets;

typedef char ClanPubEntryHeaderPresetsSizeCheck[(sizeof(ClanPubEntryHeaderPresets) == 24) ? 1 : -1];
extern const ClanPubEntryHeaderPresets gClanPubEntryHeaderTransitions;
extern u8 gClanPubEntryHeaderResourceName[];

extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiNumber_SetValue(void *element, u32 flags, u32 value);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiObj_SetRect(ClanPubEntryHeaderAccess *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(ClanPubEntryHeaderAccess *object, void *descriptors);
extern void UiObj_SetDrawPriority(ClanPubEntryHeaderAccess *object, u32 drawPriority);
extern void UiObj_ShowTree(ClanPubEntryHeaderAccess *treeCursor);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 group, void *k);
extern void UiWindow_CreateSharedWindows(u32 a);
extern void UiTextPanel_SetGroupOffset(u32 i, u32 b, u32 c);
extern void UiObj_HideTree(ClanPubEntryHeaderAccess *treeCursor);
extern void UiObj_Destroy(ClanPubEntryHeaderAccess *object);
extern void UiWindow_ReleaseSharedWindows(u32 a);
extern void ResourceLoad_RequestDestroy(u32 group);
extern u32 Stub_ReturnZero(ClanPubEntryHeaderAccess *a, u32 b);

u32 ClanPub_HandleEntryHeaderMessage(ClanPubEntryHeaderAccess *window, ClanPubEntryHeaderEvent *message)
{
    UiLayoutHeader *layoutRect;
    UiTransitionPreset transitionWords;
    ClanPubEntryHeaderInitArgs *initArgs;
    u8 descriptorCount;
    u32 layoutResource;
    switch (message->type) {
    case 1:
        initArgs = message->data;
        window->widget.kind = MENU_WIDGET_KIND_CLAN_PUB_ENTRY_HEADER;
        window->widget.lifecycleWord = 0;
        window->messageOffset = initArgs->messageOffset;
        window->entryIndex = initArgs->entryIndex;
        window->entryCount = initArgs->entryCount;
        window->layoutResource = initArgs->layoutResource;
        window->sharedStatusLayoutWasPresent = 0;
        descriptorCount = 1;
        if (gUiWindowSharedStatusLayoutResource != 0) {
            window->sharedStatusLayoutWasPresent = 1;
            descriptorCount--;
        }
        window->resourceLoadGroup = ResourceLoad_Start((u32)gClanPubEntryHeaderResourceLoadDescriptor, descriptorCount, (u32)window);
        break;
    case 7:
        layoutResource = window->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->widget.object.elementStorage, layoutResource, 0x10, window);
        }
        UiNumber_SetValue(UiElement_FindById(&window->widget.object.elementStorage, 0xd), 0, window->entryIndex + 1);
        UiNumber_SetValue(UiElement_FindById(&window->widget.object.elementStorage, 0xf), 0, window->entryCount);
        UiText_SetMessage(UiElement_FindById(&window->widget.object.elementStorage, 0xc), (u16)(window->messageOffset + 0xfa0), 0);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitionWords = gClanPubEntryHeaderTransitions.transitions;
        UiObj_ConfigureTransitions(window, &transitionWords);
        UiObj_SetDrawPriority(window, 0x65);
        UiObj_ShowTree(window);
        if (window->sharedStatusLayoutWasPresent == 0) {
            gUiWindowSharedStatusLayoutResource = ResourceLoad_GetFilePayloadByKey(window->resourceLoadGroup, gClanPubEntryHeaderResourceName);
        }
        UiWindow_CreateSharedWindows(0);
        UiTextPanel_SetGroupOffset(2, 0, 0x2c);
        break;
    case 5:
        window->widget.lifecycleFlags.ready = 1;
        break;
    case 8:
        if (window->widget.lifecycleFlags.closeRequested != 0) {
            UiObj_HideTree(window);
            window->widget.lifecycleFlags.closeRequested = 0;
        }
        break;
    case 6:
        window->widget.lifecycleFlags.closed = 1;
        if (window->widget.lifecycleFlags.destroyWhenClosed != 0) {
            UiObj_Destroy(window);
        }
        break;
    case 2:
        UiWindow_ReleaseSharedWindows(0);
        if (window->sharedStatusLayoutWasPresent == 0) {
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

// linker-alias: gClanPubCompositeModesByDisplayVariant gClanPubEntryHeaderTransitions 16 .rodata
// linker-alias: gClanPubCompositeModesByDisplayVariantUnreferencedStorage gClanPubEntryHeaderTransitions 22 .rodata
const ClanPubEntryHeaderPresets gClanPubEntryHeaderTransitions = {
    {{
        { 8, -203, 0, 0, 0 },
        { 8, -203, 0, 0, 0 },
    }},
    { 8, 8, 4, 5, 3, 9 },
    { 0, 0 },
};
