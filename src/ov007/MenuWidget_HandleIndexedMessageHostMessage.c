#include "types.h"

typedef struct {
    u8 pad0[0x78];
    s32 c0 : 1;
    s32 c1 : 1;
    s32 c2 : 1;
    s32 c3 : 1;
    s32 c4 : 1;
    s32 c5 : 1;
    s32 c6 : 1;
    s32 c7 : 1;
    s32 crest : 24;
    u8 b7c, b7d, b7e, b7f;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 brest : 27;
    u8 variant, b85, selectedIndex, b87;
    u8 indexOffsets[0xd0 - 0x88];
    u32 indexWindow, messageWindow, closePending, resourceLoadGroup;
} MenuWidgetIndexedMessageHostAccess;

typedef struct {
    u32 kind;
    u32 argument;
    u32 outputAddress;
} MenuWidgetIndexedMessageHostEvent;

extern MenuWidgetIndexedMessageHostAccess *gMenuWidgetIndexedMessageHost;
extern u8 gMenuWidgetMessageGroupLoadDescriptors[];
extern u8 gMenuWidgetAlternateMessageGroupLoadDescriptors[];
extern u32 MenuWidget_BuildMessageIndexOffsets(u32 sel, void *a, u32 b);
extern u32 ResourceLoad_Start(void *a, u32 b, void *c);
extern void UiObj_SetRect(MenuWidgetIndexedMessageHostAccess *a, u32 b, u32 c, u32 d, u32 e);
extern u32 Stub_ReturnZero(MenuWidgetIndexedMessageHostAccess *a, u32 b);
extern void UiObj_ShowTree(MenuWidgetIndexedMessageHostAccess *a);
extern void UiWindow_DestroyRequest(u32 a);
extern u32 MenuWidget_SubmitMessageIndexRequest(MenuWidgetIndexedMessageHostAccess *a, u32 b, u32 c);
extern u32 MenuWidget_CreateIndexedMessageRequest(MenuWidgetIndexedMessageHostAccess *a, u32 b, u32 c);
extern s32 UiWindow_IsRequestReadyToAdvance(u32 a);
extern void UiSequence_RequestAdvance(u32 a);
extern void UiTextPanel_HideById(u32 a);
extern u32 UiWindow_PollAndDestroyCompletedRequest(u32 a);
extern void UiObj_HideTree(MenuWidgetIndexedMessageHostAccess *a);
extern void UiWindow_SetRequestMessageId(u32 a, u32 b);
extern void UiObj_Destroy(MenuWidgetIndexedMessageHostAccess *a);
extern void ResourceLoad_RequestDestroy(u32 a);

u32 MenuWidget_HandleIndexedMessageHostMessage(MenuWidgetIndexedMessageHostAccess *window, MenuWidgetIndexedMessageHostEvent *message)
{
    switch (message->kind) {
    case 1: {
        u8 *initArgs = (u8 *)message->argument;
        u8 *loadDescriptors;
        u32 sz;
        u32 descriptorCount;
        gMenuWidgetIndexedMessageHost = window;
        window->b7c = 0x12;
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->b87 = 0;
        window->variant = initArgs[0];
        window->b85 = 0;
        window->selectedIndex = 0;
        window->indexWindow = 0;
        window->messageWindow = 0;
        window->closePending = 0;
        switch (window->variant) {
        case 0:
            loadDescriptors = gMenuWidgetMessageGroupLoadDescriptors;
            sz = 0x41;
            descriptorCount = 2;
            break;
        case 1:
            loadDescriptors = gMenuWidgetAlternateMessageGroupLoadDescriptors;
            sz = 0x48;
            descriptorCount = 2;
            break;
        }
        window->b85 = MenuWidget_BuildMessageIndexOffsets(window->variant, window->indexOffsets, sz);
        window->resourceLoadGroup = ResourceLoad_Start(loadDescriptors, descriptorCount, window);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        UiObj_ShowTree(window);
        break;
    case 3: {
        u32 messageId;
        window->b87 = 0;
        if (window->indexWindow != 0) {
            UiWindow_DestroyRequest(window->indexWindow);
        }
        window->indexWindow = MenuWidget_SubmitMessageIndexRequest(window, window->variant, window->b85);
        if (window->messageWindow != 0) {
            UiWindow_DestroyRequest(window->messageWindow);
        }
        messageId = window->indexOffsets[window->selectedIndex];
        switch (window->variant) {
        case 0:
            messageId = (u16)(messageId + 0xa7f8);
            break;
        case 1:
            messageId = (u16)(messageId + 0xa410);
            break;
        }
        window->messageWindow = MenuWidget_CreateIndexedMessageRequest(window, window->variant, messageId);
        if (window != 0) {
            window->c7 = 0;
        }
        break;
    }
    case 8:
        if (!window->b0) {
            u32 t = 1;
            if (window->indexWindow != 0) {
                if (UiWindow_IsRequestReadyToAdvance(window->indexWindow) == 0) {
                    t = 0;
                }
            }
            if (window->messageWindow != 0) {
                if (UiWindow_IsRequestReadyToAdvance(window->messageWindow) == 0) {
                    t = 0;
                }
            }
            window->b0 = t;
        }
        if (window->b1) {
            if (window->indexWindow != 0) {
                UiSequence_RequestAdvance(window->indexWindow);
            }
            if (window->messageWindow != 0) {
                UiSequence_RequestAdvance(window->messageWindow);
                UiTextPanel_HideById(0x20);
            }
            window->b1 = 0;
            window->closePending = 1;
        } else if (window->closePending != 0) {
            if (window->indexWindow != 0) {
                window->indexWindow = UiWindow_PollAndDestroyCompletedRequest(window->indexWindow);
            }
            if (window->messageWindow != 0) {
                window->messageWindow = UiWindow_PollAndDestroyCompletedRequest(window->messageWindow);
            }
            if (window->indexWindow == 0 && window->messageWindow == 0) {
                window->closePending = 0;
                UiObj_HideTree(window);
            }
        }
        break;
    case 14: {
        u16 *result = (u16 *)message->outputAddress;
        switch (window->variant) {
        case 0:
            *result = 0x3a98;
            break;
        case 1:
            *result = 0x36b0;
            break;
        }
        *result = *result + window->indexOffsets[message->argument];
        break;
    }
    case 15:
        window->selectedIndex = message->argument;
        if (window->messageWindow != 0) {
            u32 messageId = window->indexOffsets[window->selectedIndex];
            switch (window->variant) {
            case 0:
                messageId = (u16)(messageId + 0xa7f8);
                break;
            case 1:
                messageId = (u16)(messageId + 0xa410);
                break;
            }
            UiWindow_SetRequestMessageId(window->messageWindow, messageId);
        }
        break;
    case 17:
        if (window->b87 == 0) {
            window->b87 = 2;
        }
        break;
    case 4:
        if (window != 0) {
            window->c7 = 1;
        }
        break;
    case 6:
        window->b3 = 1;
        if (window->b4) {
            UiObj_Destroy(window);
            window->b4 = 0;
        }
        break;
    case 2:
        gMenuWidgetIndexedMessageHost = 0;
        if (window->indexWindow != 0) {
            UiWindow_DestroyRequest(window->indexWindow);
            window->indexWindow = 0;
        }
        if (window->messageWindow != 0) {
            UiWindow_DestroyRequest(window->messageWindow);
            window->messageWindow = 0;
        }
        ResourceLoad_RequestDestroy(window->resourceLoadGroup);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
