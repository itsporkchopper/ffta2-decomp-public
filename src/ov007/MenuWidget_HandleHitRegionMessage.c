#include "ui_transition_preset.h"
#include "menu_widget_kinds.h"


extern u8 gMenuWidgetResourceSource;
extern const UiTransitionPreset gMenuWidgetHitRegionTransitionStorage;
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern void *UiElements_BuildFromLayout(void *storageArg, void *resourceArg, u32 layoutId, void *parentObject);
extern void HitRects_Init(void *hitRects);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void HitRects_Add(void *hitRects, void *bounds, u32 hitFlags);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern void UiObj_ShowTree(void *treeCursor);
extern void HitRects_SetEnabled(void *hitRects, u32 enabled);
extern void HitRects_Register(void *hitRects);
extern void HitRects_Unregister(void *hitRects);
extern void UiObj_HideTree(void *treeCursor);
extern void UiObj_Destroy(void *object);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 MenuWidget_HandleHitRegionMessage(MenuWidgetHitRegion *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        UiLayoutHeader *layoutRect;
        void *layoutResource;
        s32 hitRect[4];
        UiTransitionPreset transitions;
        window->widget.kind = MENU_WIDGET_KIND_HIT_REGION;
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
        if (window == 0) layoutRect = 0;
        else layoutRect = UiElements_BuildFromLayout(&window->widget.object.elementStorage, layoutResource, 0xd, window);
        window->widget.lifecycleWord = 0;
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        HitRects_Init(window->hitRects);
        hitRect[0] = window->widget.object.x;
        hitRect[1] = window->widget.object.y;
        hitRect[2] = window->widget.object.x + window->widget.object.widthBits;
        hitRect[3] = window->widget.object.y + window->widget.object.heightBits;
        HitRects_Add(window->hitRects, hitRect, 2);
        transitions = gMenuWidgetHitRegionTransitionStorage;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_SetDrawPriority(window, 0x61);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        HitRects_SetEnabled(window->hitRects, 1);
        HitRects_Register(window->hitRects);
        window->widget.lifecycleFlags.ready = 1;
        break;
    case 8:
        if (window->widget.lifecycleFlags.closeRequested) {
            UiObj_HideTree(window);
            window->widget.lifecycleFlags.closeRequested = 0;
        }
        break;
    case 4:
        HitRects_SetEnabled(window->hitRects, 0);
        HitRects_Unregister(window->hitRects);
        break;
    case 6:
        window->widget.lifecycleFlags.closed = 1;
        if (window->widget.lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

const UiTransitionPreset gMenuWidgetHitRegionTransitionStorage = {{
    { 8, -96, 0, 0, 0 },
    { 8, -96, 0, 0, 0 },
}};
