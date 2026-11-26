#include "types.h"

typedef struct { u8 pad[0x9e]; s16 columnCount; u8 pad2[2]; s16 cursorColumn; s16 aa4; s16 scrollRow; s16 scrollColumn; } MenuWidgetListSelectionAccess;

static inline s32 calc(MenuWidgetListSelectionAccess *listState)
{
    if (listState == 0) {
        return 0;
    }
    return listState->columnCount * listState->scrollRow + (listState->scrollColumn + listState->cursorColumn);
}

s32 MenuWidget_GetListVisibleColumnBaseIndex(u8 *window)
{
    MenuWidgetListSelectionAccess *listState;
    if (window == 0) {
        return 0;
    }
    listState = *(MenuWidgetListSelectionAccess **)(window + 0x1d8);
    if (listState == 0) {
        return 0;
    }
    return calc(listState);
}
