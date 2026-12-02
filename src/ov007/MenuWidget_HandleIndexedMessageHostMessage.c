#include "resource_load_descriptor.h"
#include "menu_widget_kinds.h"

typedef MenuWidgetIndexedMessageHost MenuWidgetIndexedMessageHostAccess;

typedef struct {
    u32 kind;
    u32 argument;
    u32 outputAddress;
} MenuWidgetIndexedMessageHostEvent;

MenuWidgetIndexedMessageHostAccess *gMenuWidgetIndexedMessageHost;
extern const ResourceLoadDescriptor gMenuWidgetMessageGroupLoadDescriptors[2];
extern const ResourceLoadDescriptor gMenuWidgetAlternateMessageGroupLoadDescriptors[2];
extern u32 MenuWidget_BuildMessageIndexOffsets(u32 variant, void *indexOffsetsOut, u32 maximumIndexCount);
extern void UiObj_SetRect(MenuWidgetIndexedMessageHostAccess *object, u32 x, u32 y, u32 width, u32 height);
extern u32 Stub_ReturnZero(MenuWidgetIndexedMessageHostAccess *a, u32 b);
extern void UiObj_ShowTree(MenuWidgetIndexedMessageHostAccess *treeCursor);
extern void UiWindow_DestroyRequest(u32 requestAddress);
extern u32 MenuWidget_SubmitMessageIndexRequest(MenuWidgetIndexedMessageHostAccess *host, u32 mode, u32 choiceCount);
extern u32 MenuWidget_CreateIndexedMessageRequest(MenuWidgetIndexedMessageHostAccess *host, u32 mode, u32 messageId);
extern s32 UiWindow_IsRequestReadyToAdvance(u32 requestAddress);
extern void UiSequence_RequestAdvance(u32 requestAddress);
extern void UiTextPanel_HideById(u32 panelId);
extern u32 UiWindow_PollAndDestroyCompletedRequest(u32 requestAddress);
extern void UiObj_HideTree(MenuWidgetIndexedMessageHostAccess *treeCursor);
extern void UiWindow_SetRequestMessageId(u32 requestAddress, u32 messageId);
extern void UiObj_Destroy(MenuWidgetIndexedMessageHostAccess *object);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);

u32 MenuWidget_HandleIndexedMessageHostMessage(MenuWidgetIndexedMessageHostAccess *window, MenuWidgetIndexedMessageHostEvent *message)
{
    switch (message->kind) {
    case 1: {
        u8 *initArgs = (u8 *)message->argument;
        const ResourceLoadDescriptor *loadDescriptors;
        u32 maximumIndexCount;
        u32 descriptorCount;
        gMenuWidgetIndexedMessageHost = window;
        window->widget.kind = MENU_WIDGET_KIND_INDEXED_MESSAGE_HOST;
        window->widget.lifecycleWord = 0;
        window->resultCode = 0;
        window->variant = initArgs[0];
        window->indexCount = 0;
        window->selectedIndex = 0;
        window->indexRequest = 0;
        window->messageRequest = 0;
        window->closePending = 0;
        switch (window->variant) {
        case 0:
            loadDescriptors = gMenuWidgetMessageGroupLoadDescriptors;
            maximumIndexCount = 0x41;
            descriptorCount = 2;
            break;
        case 1:
            loadDescriptors = gMenuWidgetAlternateMessageGroupLoadDescriptors;
            maximumIndexCount = 0x48;
            descriptorCount = 2;
            break;
        }
        window->indexCount = MenuWidget_BuildMessageIndexOffsets(window->variant, window->indexOffsets, maximumIndexCount);
        window->resourceLoadGroup = ResourceLoad_Start((u32)loadDescriptors, descriptorCount, (u32)window);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        UiObj_ShowTree(window);
        break;
    case 3: {
        u32 messageId;
        window->resultCode = 0;
        if (window->indexRequest != 0) {
            UiWindow_DestroyRequest(window->indexRequest);
        }
        window->indexRequest = MenuWidget_SubmitMessageIndexRequest(window, window->variant, window->indexCount);
        if (window->messageRequest != 0) {
            UiWindow_DestroyRequest(window->messageRequest);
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
        window->messageRequest = MenuWidget_CreateIndexedMessageRequest(window, window->variant, messageId);
        if (window != 0) {
            window->widget.object.dispatchSuppressed = 0;
        }
        break;
    }
    case 8:
        if (!window->widget.lifecycleFlags.ready) {
            u32 allChildrenReady = 1;
            if (window->indexRequest != 0) {
                if (UiWindow_IsRequestReadyToAdvance(window->indexRequest) == 0) {
                    allChildrenReady = 0;
                }
            }
            if (window->messageRequest != 0) {
                if (UiWindow_IsRequestReadyToAdvance(window->messageRequest) == 0) {
                    allChildrenReady = 0;
                }
            }
            window->widget.lifecycleFlags.ready = allChildrenReady;
        }
        if (window->widget.lifecycleFlags.closeRequested) {
            if (window->indexRequest != 0) {
                UiSequence_RequestAdvance(window->indexRequest);
            }
            if (window->messageRequest != 0) {
                UiSequence_RequestAdvance(window->messageRequest);
                UiTextPanel_HideById(0x20);
            }
            window->widget.lifecycleFlags.closeRequested = 0;
            window->closePending = 1;
        } else if (window->closePending != 0) {
            if (window->indexRequest != 0) {
                window->indexRequest = UiWindow_PollAndDestroyCompletedRequest(window->indexRequest);
            }
            if (window->messageRequest != 0) {
                window->messageRequest = UiWindow_PollAndDestroyCompletedRequest(window->messageRequest);
            }
            if (window->indexRequest == 0 && window->messageRequest == 0) {
                window->closePending = 0;
                UiObj_HideTree(window);
            }
        }
        break;
    case 14: {
        u16 *choiceMessageIdOut = (u16 *)message->outputAddress;
        switch (window->variant) {
        case 0:
            *choiceMessageIdOut = 0x3a98;
            break;
        case 1:
            *choiceMessageIdOut = 0x36b0;
            break;
        }
        *choiceMessageIdOut = *choiceMessageIdOut + window->indexOffsets[message->argument];
        break;
    }
    case 15:
        window->selectedIndex = message->argument;
        if (window->messageRequest != 0) {
            u32 messageId = window->indexOffsets[window->selectedIndex];
            switch (window->variant) {
            case 0:
                messageId = (u16)(messageId + 0xa7f8);
                break;
            case 1:
                messageId = (u16)(messageId + 0xa410);
                break;
            }
            UiWindow_SetRequestMessageId(window->messageRequest, messageId);
        }
        break;
    case 17:
        if (window->resultCode == 0) {
            window->resultCode = 2;
        }
        break;
    case 4:
        if (window != 0) {
            window->widget.object.dispatchSuppressed = 1;
        }
        break;
    case 6:
        window->widget.lifecycleFlags.closed = 1;
        if (window->widget.lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(window);
            window->widget.lifecycleFlags.destroyWhenClosed = 0;
        }
        break;
    case 2:
        gMenuWidgetIndexedMessageHost = 0;
        if (window->indexRequest != 0) {
            UiWindow_DestroyRequest(window->indexRequest);
            window->indexRequest = 0;
        }
        if (window->messageRequest != 0) {
            UiWindow_DestroyRequest(window->messageRequest);
            window->messageRequest = 0;
        }
        ResourceLoad_RequestDestroy(window->resourceLoadGroup);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
