#include "pad.h"
#include "menu_widget_kinds.h"

extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32);
extern u32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern void Touch_SuppressRelease(void);
extern void MenuWidget_SetCompositeListElementsVisible(u32);
extern u32 MenuWidget_ResolveCompositeInputAction(MenuWidgetCompositeMenu *, u32);
extern void MenuWidget_CreateCompositeChoiceWindow(MenuWidgetCompositeMenu *, u32);
extern u32 MenuWidget_GetCompositePageView(u32, u32);
extern void MenuWidget_SetContentListView(MenuWidgetContentLists *, u32);
extern void MenuWidget_UpdateNumberRowImage(MenuWidgetNumberRow *, u32);
extern void Sound_PlayMenuEffect(u32);
extern void MenuWidget_HandleListScrollInput(MenuWidgetContentLists *);

void MenuWidget_HandleCompositeMenuInput(MenuWidgetCompositeMenu *compositeMenu)
{
    u32 repeatInputBits;
    u32 t;
    u32 inputAction;
    u32 pageChanged;
    u32 pressedInputBits;
    MenuWidgetContentLists *contentLists;
    MenuWidgetNumberRow *numberRow;
    u8 touchCoordinates[4];
    pressedInputBits = Pad_GetPressed();
    repeatInputBits = Pad_GetRepeat();
    t = Touch_GetFlags();
    inputAction = 0x13;
    pageChanged = 0;
    if (!compositeMenu->widget.lifecycleFlags.ready) {
        return;
    }
    if (compositeMenu->choiceWindow != 0 || compositeMenu->resultCode != 0) {
        return;
    }
    contentLists = compositeMenu->contentLists;
    if (contentLists != 0 && (t & 2)) {
        if (UiTextPanel_GetTouchStateById(contentLists->textPanelId) == 3) {
            pressedInputBits = 2;
        } else if (Touch_GetPos(&touchCoordinates[3], &touchCoordinates[2]) != 0) {
            if (HitRects_FindAt(contentLists->hitRects, touchCoordinates[3], touchCoordinates[2], 1) >= 0) {
                pressedInputBits = 1;
            }
        }
    }
    numberRow = compositeMenu->numberRow;
    if (numberRow != 0 && (t & 0xc)) {
        if (Touch_GetPos(&touchCoordinates[1], &touchCoordinates[0]) != 0) {
            if (HitRects_FindAt(numberRow->hitRects, touchCoordinates[1], touchCoordinates[0], 8) >= 0) {
                if (t & 4) {
                    pressedInputBits = 0x10;
                    repeatInputBits = pressedInputBits;
                } else {
                    repeatInputBits = 0x10;
                }
                Touch_SuppressRelease();
            }
        }
    }
    if (pressedInputBits & 3) {
        t = pressedInputBits & 1;
        if (t) {
            MenuWidget_SetCompositeListElementsVisible(0);
        }
        inputAction = MenuWidget_ResolveCompositeInputAction(compositeMenu, t != 0);
    }
    switch (inputAction) {
    case 0x11:
        compositeMenu->resultCode = 3;
        return;
    case 0x12:
        compositeMenu->resultCode = 2;
        return;
    default:
        MenuWidget_CreateCompositeChoiceWindow(compositeMenu, inputAction);
        return;
    case 0x13: {
        u32 pageCount = compositeMenu->pageCount;
        if (pageCount >= 2) {
            if (repeatInputBits & 0x20) {
                if (compositeMenu->pageIndex != 0) {
                    compositeMenu->pageIndex = compositeMenu->pageIndex - 1;
                    pageChanged = 1;
                } else if (pressedInputBits & 0x20) {
                    compositeMenu->pageIndex = pageCount - 1;
                    pageChanged = 1;
                }
            } else if (repeatInputBits & 0x10) {
                if (compositeMenu->pageIndex < (s32)(pageCount - 1)) {
                    compositeMenu->pageIndex = compositeMenu->pageIndex + 1;
                    pageChanged = 1;
                } else if (pressedInputBits & 0x10) {
                    compositeMenu->pageIndex = 0;
                    pageChanged = 1;
                }
            }
            if (pageChanged) {
                if (compositeMenu->contentLists != 0) {
                    MenuWidget_SetContentListView(compositeMenu->contentLists, MenuWidget_GetCompositePageView(compositeMenu->menuKind, compositeMenu->pageIndex));
                }
                if (compositeMenu->numberRow != 0) {
                    MenuWidget_UpdateNumberRowImage(compositeMenu->numberRow, compositeMenu->pageIndex);
                }
                Sound_PlayMenuEffect(8);
            }
        }
        if (pageChanged) {
            return;
        }
        if (compositeMenu->contentLists == 0) {
            return;
        }
        MenuWidget_HandleListScrollInput(compositeMenu->contentLists);
        return;
    }
    }
}
