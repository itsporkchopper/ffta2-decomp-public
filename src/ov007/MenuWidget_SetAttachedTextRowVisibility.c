#include "menu_widget_kinds.h"
extern void MenuWidget_SetTextRowChildVisibility(MenuWidgetTextRow *textRow, s32 childVisible);
void MenuWidget_SetAttachedTextRowVisibility(MenuWidgetContentLists *window, u32 visibilityInput) {
    if (window->attachedTextRow != 0) {
        window->viewFlags.textRowVisibilityRequest = visibilityInput;
        MenuWidget_SetTextRowChildVisibility(window->attachedTextRow, window->viewFlags.textRowVisibilityRequest);
    }
}
