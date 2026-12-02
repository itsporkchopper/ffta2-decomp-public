#include "menu_widget_kinds.h"
typedef struct MenuWidgetTransitionStorage {
    u16 descriptorStorage[8];
} MenuWidgetTransitionStorage;
typedef struct MenuWidgetHitRect {
    s32 x, y, right, bottom;
} MenuWidgetHitRect;

extern u32 MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern u32 MenuWidget_GetGridContentFlowLayoutResource(void);
extern u32 ClanPub_GetResource(void);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(UiElement *textElement, u32 messageId, u32 b);
extern void MenuWidget_SetTextRowChildVisibility(MenuWidgetTextRow *textRow, u32 childVisible);
extern void UiObj_SetRect(MenuWidgetTextRow *object, s32 x, s32 y, u32 width, u32 height);
extern void HitRects_Init(void *hitRects);
extern void HitRects_Add(void *hitRects, MenuWidgetHitRect *rectangle, u32 hitFlags);
extern void UiObj_ConfigureTransitions(MenuWidgetTextRow *object, MenuWidgetTransitionStorage *descriptors);
extern void UiObj_ShowTree(MenuWidgetTextRow *treeCursor);
extern void HitRects_Register(void *hitRects);
extern void UiObj_HideTree(MenuWidgetTextRow *treeCursor);
extern void HitRects_Unregister(void *hitRects);
extern void UiObj_Destroy(MenuWidgetTextRow *object);
extern u32 Stub_ReturnZero(MenuWidgetTextRow *a, u32 b);
extern u8 gMenuWidgetResourceSource[];
extern MenuWidgetTransitionStorage gMenuWidgetTextRowTransitionStorage;

u32 MenuWidget_HandleTextRowMessage(MenuWidgetTextRow *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        UiLayoutHeader *layoutRect;
        u32 layoutResource;
        MenuWidgetHitRect hitRect;
        MenuWidgetTransitionStorage transitions;
        window->kind = MENU_WIDGET_KIND_TEXT_ROW;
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
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->object.elementStorage, layoutResource, 0x12, window);
        }
        window->lifecycleWord = 0;
        window->rowIndex = initArgs[0];
        window->messageId = *(u16 *)(initArgs + 2);
        UiText_SetMessage(UiElement_FindById(&window->object.elementStorage, 0xa), window->messageId, 0);
        MenuWidget_SetTextRowChildVisibility(window, *(u32 *)(initArgs + 4));
        UiObj_SetRect(window, layoutRect->originX, (s16)(layoutRect->height * window->rowIndex + layoutRect->originY), layoutRect->width, layoutRect->height);
        HitRects_Init(window->hitRects);
        hitRect.x = window->object.x;
        hitRect.y = window->object.y + 2;
        hitRect.right = hitRect.x + window->object.widthBits;
        hitRect.bottom = hitRect.y + window->object.heightBits - 4;
        HitRects_Add(window->hitRects, &hitRect, 8);
        transitions = gMenuWidgetTextRowTransitionStorage;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        HitRects_Register(window->hitRects);
        window->flags.ready = 1;
        break;
    case 8:
        if (window->flags.closeRequested) {
            UiObj_HideTree(window);
            window->flags.closeRequested = 0;
        }
        break;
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
