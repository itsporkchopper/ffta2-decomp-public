#include "types.h"
typedef struct {
    u8 pad[0x2ec];
    u32 f0 : 1;
    u32 f1 : 1;
    s32 textRowVisibilityRequest : 1;
    u8 pad2[0x3fc - 0x2f0];
    void *attachedTextRow;
} MenuWidgetAttachedTextRowView;
extern void MenuWidget_SetTextRowChildVisibility(void *a, s32 b);
void MenuWidget_SetAttachedTextRowVisibility(MenuWidgetAttachedTextRowView *window, u32 visibilityInput) {
    if (window->attachedTextRow != 0) {
        window->textRowVisibilityRequest = visibilityInput;
        MenuWidget_SetTextRowChildVisibility(window->attachedTextRow, window->textRowVisibilityRequest);
    }
}
