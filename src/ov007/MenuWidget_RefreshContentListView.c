#include "types.h"
typedef struct {
    s16 x, y;
    u16 w, h;
} Rc;
typedef struct {
    u8 pad[0xc];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} MenuWidgetElementRectAccess;
typedef struct {
    u8 pad[0x1c];
    s16 originX;
    s16 originY;
    u8 pad2[0x84 - 0x20];
    u8 f84;
    u8 pad3[2];
    u8 viewIndex;
    u8 pad4[0x1d5 - 0x88];
    u8 f1d5;
    u8 pad5[0x2ec - 0x1d6];
    u32 f0 : 1;
    s32 f1 : 1;
    u8 pad6[0x3e4 - 0x2f0];
    u8 *viewLists[4];
} MenuWidgetContentViewAccess;
extern void MenuWidget_ConfigureActiveContentView(void *a);
extern void MenuWidget_NoopContentViewUpdate(void *a, u32 b);
extern void MenuWidget_UpdateEntryGroupDisplays(void *a, u32 b);
extern void MenuWidget_UpdateEntryDetailMessages(void *a, u32 b);
extern void MenuWidget_HideUnitPreviewsIfDisabled(void *a, u32 b);
extern void HitRects_Unregister(void *a);
extern void HitRects_Init(void *a);
extern MenuWidgetElementRectAccess *UiElement_FindById(void *a, u32 b);
extern MenuWidgetElementRectAccess *UiElement_GetFollowingElement(void *a, u32 b);
extern void HitRects_Add(void *a, void *b, u32 c);
extern void UiList_AddScrollbarHitRects(void *a, void *b);
extern void HitRects_Register(void *a);
extern void UiList_InitHitRects(void *a, void *b, u32 c, u32 d);

void MenuWidget_RefreshContentListView(MenuWidgetContentViewAccess *window) {
    s32 hitRect[4];
    MenuWidgetElementRectAccess *elementRect;
    MenuWidget_ConfigureActiveContentView(window);
    if (!window->f1) {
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
    HitRects_Unregister((u8 *)window + 0x8c);
    HitRects_Init((u8 *)window + 0x8c);
    if (window->f84 == 0) {
        elementRect = UiElement_GetFollowingElement(UiElement_FindById((u8 *)window + 0x24, 0xa), 8);
        hitRect[0] = window->originX + elementRect->x;
        hitRect[1] = window->originY + elementRect->y;
        hitRect[2] = window->originX + elementRect->x + elementRect->width;
        hitRect[3] = window->originY + elementRect->y + elementRect->height;
        HitRects_Add((u8 *)window + 0x8c, hitRect, 1);
        if (window->viewIndex == 0) {
            UiList_AddScrollbarHitRects(window->viewLists[window->viewIndex], (u8 *)window + 0x8c);
        }
        HitRects_Register((u8 *)window + 0x8c);
        return;
    }
    if (window->viewLists[window->viewIndex] != 0) {
        UiList_InitHitRects(window->viewLists[window->viewIndex], (u8 *)window + 0x8c, 0xffff, 0);
    }
    {
        u8 v = window->f1d5;
        u8 *viewList = window->viewLists[window->viewIndex];
        if (viewList != 0) {
            viewList[0xbf] = v;
        }
    }
}
