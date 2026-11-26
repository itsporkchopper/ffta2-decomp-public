#include "types.h"

typedef struct UiPositionView {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
} UiPositionView;

typedef struct UiListScrollView {
    u8 pad0[0x7c];
    UiPositionView *child;
    u8 pad80[0x14];
    s16 cellWidth;
    s16 cellHeight;
    u8 pad98[0x0e];
    s16 scrollRow;
    s16 scrollColumn;
} UiListScrollView;

s32 UiList_UpdateScrollOffset(UiListScrollView *list)
{
    s32 negativeScrollColumn = -list->scrollColumn;
    s32 negativeScrollRow = -list->scrollRow;
    s16 childX = negativeScrollColumn * list->cellWidth;
    s16 childY = negativeScrollRow * list->cellHeight;
    s32 changed = 0;
    if (list->child->y != childY) {
        list->child->y = childY;
        changed = 1;
    }
    if (list->child->x != childX) {
        changed = 1;
        list->child->x = childX;
    }
    return changed;
}
