#include "pad.h"
#include "menu_widget_kinds.h"

typedef struct { u16 a, b; } MenuWidgetTransitionChunk;

extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u32 textBufferSlotBlockCount);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, void *resourceArg, u32 layoutId, void *parentObject);
extern UiChildListElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiList_SetItemDrawCallback(void *listState, void *drawCallback);
extern void MenuWidget_ApplyListRecord(MenuWidgetList *window, void *record, u32 configureMinimumRows);
extern void UiObj_SetRect(MenuWidgetList *object, s32 x, s32 y, u32 width, u32 height);
extern void MenuWidget_AdjustListViewport(MenuWidgetList *window);
extern void UiList_InitHitRects(void *list, void *hitRects, u32 elementId, u32 skipHitRectPopulation);
extern void UiObj_ConfigureTransitions(MenuWidgetList *object, void *descriptors);
extern void UiObj_ShowTree(MenuWidgetList *treeCursor);
extern void HitRects_Register(void *hitRects);
extern void UiObj_HideTree(MenuWidgetList *treeCursor);

struct UiObjectMessageHandlerPrefixView;

extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *list, u32 keyMask, u32 navigationKeys, u32 d, u32 touchInputBits);
extern s32 UiObj_CallHandler(struct UiObjectMessageHandlerPrefixView *object, void *message);
extern void HitRects_Unregister(void *hitRects);
extern void UiObj_Destroy(MenuWidgetList *object);
extern u32 Stub_ReturnZero(MenuWidgetList *o, u32 a);
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern u8 gMenuWidgetResourceSource[];
extern MenuWidgetTransitionChunk gMenuWidgetListTransitionPrefixStorage[];
extern void MenuWidget_DrawListRow(void);

u32 MenuWidget_HandleListMessage(MenuWidgetList *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        void *layoutResource;
        UiLayoutHeader *layoutRect;
        MenuWidgetTransitionChunk transitions[4];
        UiChildListElement *listElement;
        window->kind = MENU_WIDGET_KIND_LIST;
        window->presetIndex = initArgs[0];
        if (window) {
            UiElements_SetTextBufferSlotBlockCount(window->hitRects - 0x70, 0x3e);
        }
        switch (gMenuWidgetResourceSource[0]) {
        case 0:
            layoutResource = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            layoutResource = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            layoutResource = ClanPub_GetResource();
            break;
        default:
            layoutResource = 0;
            break;
        }
        if (window) {
            layoutRect = UiElements_BuildFromLayout(&window->object.elementStorage, layoutResource, 0, window);
        } else {
            layoutRect = 0;
        }
        listElement = UiElement_FindById(&window->object.elementStorage, 0xf);
        window->listState = listElement->childList;
        {
            u8 cancelTextPanelId = initArgs[1];
            if (window->listState) {
                window->listState->cancelTextPanelId = cancelTextPanelId;
            }
        }
        UiList_SetItemDrawCallback(window->listState, MenuWidget_DrawListRow);
        MenuWidget_ApplyListRecord(window, *(void **)(initArgs + 4), 1);
        window->lifecycleWord = 0;
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        MenuWidget_AdjustListViewport(window);
        UiList_InitHitRects(window->listState, window->hitRects, 0xffff, 0);
        {
            u32 i;
            MenuWidgetTransitionChunk *transitionDestination = transitions;
            MenuWidgetTransitionChunk *transitionSource = gMenuWidgetListTransitionPrefixStorage;
            for (i = 4; i != 0; i--) {
                *transitionDestination = *transitionSource;
                transitionSource++;
                transitionDestination++;
            }
        }
        UiObj_ConfigureTransitions(window, transitions);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        HitRects_Register(window->hitRects);
        window->flags.ready = 1;
        break;
    case 8:
        if (!window->flags.interactionSuppressed && window->flags.closeRequested) {
            UiObj_HideTree(window);
            window->flags.closeRequested = 0;
        }
        break;
    case 12:
        if (!window->flags.interactionSuppressed) {
            UiList *listState = window->listState;
            u32 pressedInput = Pad_GetPressed();
            u32 repeatInput = Pad_GetRepeat();
            u32 heldInput = Pad_GetHeld();
            UiList_HandleInput(listState, pressedInput, repeatInput, heldInput, Touch_GetFlags());
        }
        break;
    case 13:
        return UiObj_CallHandler(*(struct UiObjectMessageHandlerPrefixView **)(gMenuWidgetResourceSource + 8), message);
    case 4:
        HitRects_Unregister(window->hitRects);
        break;
    case 6:
        window->flags.closed = 1;
        if (window->flags.destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
