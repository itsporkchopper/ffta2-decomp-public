#include "ui_transition_preset.h"
#include "menu_widget_kinds.h"


extern u8 gMenuWidgetResourceSource;
extern const UiTransitionPreset gMenuWidgetNumberRowTransitionStorage;
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern void *UiElements_BuildFromLayout(void *storageArg, void *resourceArg, u32 layoutId, void *parentObject);
extern void HitRects_Init(void *hitRects);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void HitRects_Add(void *hitRects, void *rectangle, u32 hitFlags);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern void UiObj_ShowTree(void *treeCursor);
extern void HitRects_SetEnabled(void *hitRects, u32 enabled);
extern void HitRects_Register(void *hitRects);
extern void HitRects_Unregister(void *hitRects);
extern void UiObj_HideTree(void *treeCursor);
extern void UiObj_Destroy(void *object);
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiNumber_UpdateDigitImages(void *, u32, u32, u32, u32);
extern void MenuWidget_SetNumberRowValue(void *, u32);
extern void MenuWidget_UpdateNumberRowImage(void *, u32);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 MenuWidget_HandleNumberRowMessage(MenuWidgetNumberRow *object, u32 *message)
{
    switch (message[0]) {
    case 1: {
        UiLayoutHeader *layoutRect;
        u8 *initArgs = (u8 *)message[1];
        void *layoutResource;
        s32 hitRect[4];
        UiTransitionPreset transitions;
        object->widget.kind = MENU_WIDGET_KIND_NUMBER_ROW;
        switch (gMenuWidgetResourceSource) {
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
        if (object == 0) layoutRect = 0;
        else layoutRect = UiElements_BuildFromLayout(&object->widget.object.elementStorage, layoutResource, 5, object);
        object->widget.lifecycleWord = 0;
        object->imageOffset = initArgs[1];
        object->value = initArgs[0];
        UiNumber_UpdateDigitImages(UiElement_FindById(&object->widget.object.elementStorage, 6), 0xc, 1, 0, object->value);
        MenuWidget_SetNumberRowValue(object, object->value);
        MenuWidget_UpdateNumberRowImage(object, object->imageOffset);
        UiObj_SetRect(object, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        HitRects_Init(object->hitRects);
        hitRect[0] = object->widget.object.x;
        hitRect[1] = object->widget.object.y;
        hitRect[2] = object->widget.object.x + object->widget.object.widthBits;
        hitRect[3] = object->widget.object.y + object->widget.object.heightBits;
        HitRects_Add(object->hitRects, hitRect, 8);
        transitions = gMenuWidgetNumberRowTransitionStorage;
        UiObj_ConfigureTransitions(object, &transitions);
        UiObj_SetDrawPriority(object, 0x62);
        UiObj_ShowTree(object);
        break;
    }
    case 5:
        HitRects_SetEnabled(object->hitRects, 1);
        HitRects_Register(object->hitRects);
        object->widget.lifecycleFlags.ready = 1;
        break;
    case 8:
        if (object->widget.lifecycleFlags.closeRequested) {
            UiObj_HideTree(object);
            object->widget.lifecycleFlags.closeRequested = 0;
        }
        break;
    case 4:
        HitRects_SetEnabled(object->hitRects, 0);
        HitRects_Unregister(object->hitRects);
        break;
    case 6:
        object->widget.lifecycleFlags.closed = 1;
        if (object->widget.lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(object);
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}

const UiTransitionPreset gMenuWidgetNumberRowTransitionStorage = {{
    { 8, -96, 0, 0, 0 },
    { 8, -96, 0, 0, 0 },
}};
