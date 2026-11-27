#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[0x7c - 0x20];
    u8 widgetKind;
    u8 pad2[3];
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 f2 : 1;
    s32 closed : 1;
    s32 destroyWhenClosed : 1;
    s32 fpad : 27;
    u8 hitRects[0x1c8 - 0x84];
    u8 presetIndex;
} MenuWidgetTextChoiceWindowView;
typedef struct {
    u32 kind;
    u8 *initializationArgs;
} MenuWidgetTextChoiceEvent;
typedef struct {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} MenuWidgetTextChoiceLayoutRectView;
typedef struct {
    u8 pad[8];
    s32 pad8 : 22;
    s32 visible : 1;
    s32 pad9 : 9;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} MenuWidgetTextChoiceElementRectView;
typedef struct {
    s16 descriptorStorage[8];
} MenuWidgetTextChoiceTransitionPair;
typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} MenuWidgetTextChoiceHitRect;

extern u8 gMenuWidgetResourceSource[];
extern u16 gMenuWidgetTextChoiceMessageIdPrefixStorage[];
extern MenuWidgetTextChoiceTransitionPair gMenuWidgetTextChoiceTransitionStorage;

extern u32 MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern u32 MenuWidget_GetGridContentFlowLayoutResource(void);
extern u32 ClanPub_GetResource(void);
extern MenuWidgetTextChoiceLayoutRectView *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(MenuWidgetTextChoiceWindowView *window, s32 x, s32 y, u32 width, u32 height);
extern u32 MenuWidget_CollectTextChoiceElements(MenuWidgetTextChoiceWindowView *window, MenuWidgetTextChoiceElementRectView **choiceElementsOut);
extern void HitRects_Init(void *hitRects);
extern u8 MenuWidget_GetListPresetCode(u32 presetIndex, u32 codeIndex);
extern void UiText_SetMessage(MenuWidgetTextChoiceElementRectView *textElement, u32 messageId, u32 z);
extern s32 Msg_MeasureMaxLineWidth(u32 messageId, u32 v);
extern void HitRects_Add(void *hitRects, MenuWidgetTextChoiceHitRect *rectangle, u32 rectangleFlags);
extern void MenuWidget_SetTextChoiceSelection(MenuWidgetTextChoiceWindowView *window, u32 selectionIndex);
extern void UiObj_ConfigureTransitions(MenuWidgetTextChoiceWindowView *window, MenuWidgetTextChoiceTransitionPair *transitionDescriptors);
extern void UiObj_ShowTree(MenuWidgetTextChoiceWindowView *window);
extern void HitRects_Register(void *hitRects);
extern void UiObj_HideTree(MenuWidgetTextChoiceWindowView *window);
extern void HitRects_Unregister(void *hitRects);
extern void UiObj_Destroy(MenuWidgetTextChoiceWindowView *window);
extern u32 Stub_ReturnZero(MenuWidgetTextChoiceWindowView *o, u32 a);

u32 MenuWidget_HandleTextChoiceMessage(MenuWidgetTextChoiceWindowView *window, MenuWidgetTextChoiceEvent *message)
{
    u8 *initializationArgs;
    MenuWidgetTextChoiceElementRectView *choiceElements[3];
    MenuWidgetTextChoiceHitRect choiceHitRect;
    MenuWidgetTextChoiceTransitionPair transitionDescriptors;
    MenuWidgetTextChoiceLayoutRectView *layoutRect;
    s32 choiceCount;
    u32 layoutResource;
    s32 choiceIndex;
    switch (message->kind) {
    case 1:
        initializationArgs = message->initializationArgs;
        window->widgetKind = 1;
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
            layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutResource, 9, window);
        }
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->presetIndex = initializationArgs[0];
        choiceCount = MenuWidget_CollectTextChoiceElements(window, choiceElements);
        HitRects_Init(window->hitRects);
        if (choiceCount != 0) {
            choiceIndex = 0;
            goto c1;
b1:
            {
                u32 messageId = gMenuWidgetTextChoiceMessageIdPrefixStorage[MenuWidget_GetListPresetCode(window->presetIndex, (u8)choiceIndex)];
                UiText_SetMessage(choiceElements[choiceIndex], messageId, 0);
                choiceHitRect.x0 = window->x + choiceElements[choiceIndex]->x;
                choiceHitRect.y0 = window->y + choiceElements[choiceIndex]->y;
                choiceHitRect.x1 = choiceHitRect.x0 + Msg_MeasureMaxLineWidth(messageId, 0);
                choiceHitRect.y1 = choiceHitRect.y0 + choiceElements[choiceIndex]->height;
                HitRects_Add(window->hitRects, &choiceHitRect, 4);
            }
            choiceIndex++;
c1:
            if (choiceIndex < choiceCount) goto b1;
            goto c2;
b2:
            choiceElements[choiceIndex]->visible = 0;
            choiceIndex++;
c2:
            if (choiceIndex < 3) goto b2;
        }
        MenuWidget_SetTextChoiceSelection(window, initializationArgs[1]);
        transitionDescriptors = gMenuWidgetTextChoiceTransitionStorage;
        UiObj_ConfigureTransitions(window, &transitionDescriptors);
        UiObj_ShowTree(window);
        break;
    case 5:
        HitRects_Register(window->hitRects);
        window->ready = 1;
        break;
    case 8:
        if (window->closeRequested) {
            UiObj_HideTree(window);
            window->closeRequested = 0;
        }
        break;
    case 4:
        HitRects_Unregister(window->hitRects);
        break;
    case 6:
        window->closed = 1;
        if (window->destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
