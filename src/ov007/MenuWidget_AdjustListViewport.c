#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "menu_widget_kinds.h"

extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern u8 *UiResource_FindLayoutById(void *resource, u32 layoutId);
extern u8 gMenuWidgetListRowVisibilityGroup0Storage[];
extern u8 gMenuWidgetResourceSource[];

void MenuWidget_AdjustListViewport(MenuWidgetList *window)
{
    UiElement *resizedElements[3];
    UiElement *shiftedElements[3];
    u8 resizedElementIds[3];
    u8 shiftedElementIds[3];
    s32 i;
    u8 *layoutHeader;
    s32 heightDelta;
    layoutHeader = 0;
    resizedElementIds[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ec];
    resizedElementIds[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ed];
    resizedElementIds[2] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ee];
    shiftedElementIds[0] = gMenuWidgetListRowVisibilityGroup0Storage[0x2ef];
    shiftedElementIds[1] = gMenuWidgetListRowVisibilityGroup0Storage[0x2f0];
    shiftedElementIds[2] = gMenuWidgetListRowVisibilityGroup0Storage[0x2f1];
    switch (window->presetIndex) {
    case 0:
    case 3:
    case 4:
        switch (gMenuWidgetResourceSource[0]) {
        case 0:
            layoutHeader = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            layoutHeader = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            layoutHeader = ClanPub_GetResource();
            break;
        }
        layoutHeader = UiResource_FindLayoutById(layoutHeader, 9);
        break;
    case 1:
    case 2:
    case 5:
        return;
    }
    i = 0;
    goto c1;
b1:
    resizedElements[i] = UiElement_FindById(&window->object.elementStorage, resizedElementIds[i]);
    shiftedElements[i] = UiElement_FindById(&window->object.elementStorage, shiftedElementIds[i]);
    i++;
c1:
    if (i < 3) goto b1;
    if (layoutHeader == 0) {
        return;
    }
    heightDelta = *(u16 *)(layoutHeader + 0xa) - 4;
    window->object.y -= heightDelta;
    window->object.heightBits += heightDelta;
    i = 0;
    goto c2;
b2:
    resizedElements[i]->heightBits += heightDelta;
    shiftedElements[i]->y += heightDelta;
    i++;
c2:
    if (i < 3) goto b2;
}
#pragma opt_lifetimes reset
