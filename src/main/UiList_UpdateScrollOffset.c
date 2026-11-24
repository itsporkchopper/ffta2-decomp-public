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
    s32 a = -list->scrollColumn;
    s32 b = -list->scrollRow;
    s16 x = a * list->cellWidth;
    s16 y = b * list->cellHeight;
    s32 changed = 0;
    if (list->child->y != y) {
        list->child->y = y;
        changed = 1;
    }
    if (list->child->x != x) {
        changed = 1;
        list->child->x = x;
    }
    return changed;
}
