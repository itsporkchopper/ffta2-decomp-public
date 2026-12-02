#include "menu_widget_kinds.h"
#include "ui_list.h"
extern void MenuWidget_ConfigureActiveContentView(void *window);
extern void MenuWidget_NoopContentViewUpdate(void *a, u32 b);
extern void MenuWidget_UpdateEntryGroupDisplays(void *window, u32 displayFlag);
extern void MenuWidget_UpdateEntryDetailMessages(void *contentWindow, u32 populateMessages);
extern void MenuWidget_HideUnitPreviewsIfDisabled(void *window, u32 enabled);
extern void HitRects_Unregister(void *hitRects);
extern void HitRects_Init(void *hitRects);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern UiElement *UiElement_GetFollowingElement(void *element, u32 followingIndex);
extern void HitRects_Add(void *hitRects, void *rectangle, u32 hitFlags);
extern void UiList_AddScrollbarHitRects(void *list, void *hitRectList);
extern void HitRects_Register(void *hitRects);
extern void UiList_InitHitRects(void *list, void *hitRects, u32 elementId, u32 skipHitRectPopulation);

void MenuWidget_RefreshContentListView(MenuWidgetContentLists *window) {
    s32 hitRect[4];
    UiElement *elementRect;
    MenuWidget_ConfigureActiveContentView(window);
    if (!window->viewFlags.contentViewEnabled) {
        return;
    }
    switch (window->viewIndex) {
    case 0:
        MenuWidget_NoopContentViewUpdate(window, 1);
        break;
    case 1:
        MenuWidget_UpdateEntryGroupDisplays(window, 1);
        break;
    case 2:
        MenuWidget_UpdateEntryDetailMessages(window, 1);
        break;
    case 3:
        MenuWidget_HideUnitPreviewsIfDisabled(window, 1);
        break;
    }
    HitRects_Unregister(window->hitRects);
    HitRects_Init(window->hitRects);
    if (window->contentMode == 0) {
        elementRect = UiElement_GetFollowingElement(UiElement_FindById(&window->object.elementStorage, 0xa), 8);
        hitRect[0] = window->object.x + elementRect->x;
        hitRect[1] = window->object.y + elementRect->y;
        hitRect[2] = window->object.x + elementRect->x + elementRect->widthBits;
        hitRect[3] = window->object.y + elementRect->y + elementRect->heightBits;
        HitRects_Add(window->hitRects, hitRect, 1);
        if (window->viewIndex == 0) {
            UiList_AddScrollbarHitRects(window->viewLists[window->viewIndex], window->hitRects);
        }
        HitRects_Register(window->hitRects);
        return;
    }
    if (window->viewLists[window->viewIndex] != 0) {
        UiList_InitHitRects(window->viewLists[window->viewIndex], window->hitRects, 0xffff, 0);
    }
    {
        u8 cancelTextPanelId = window->textPanelId;
        UiList *viewList = window->viewLists[window->viewIndex];
        if (viewList != 0) {
            viewList->cancelTextPanelId = cancelTextPanelId;
        }
    }
}
