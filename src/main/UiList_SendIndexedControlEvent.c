#include "types.h"

extern s32 UiObj_SendControlEvent(void *receiver, s32 eventCode, s32 eventValue);

s32 UiList_SendIndexedControlEvent(u8 *list, s32 eventCode)
{
    u8 *parent;
    s32 selectionIndex;
    if (list != 0 && (parent = *(u8 **)(list + 0x80)) != 0) {
        if (list == 0) {
            selectionIndex = 0;
        } else {
            s32 scrollColumn = *(s16 *)(list + 0xa8);
            s32 cursorColumn = *(s16 *)(list + 0xa2);
            s32 scrollRow = *(s16 *)(list + 0xa6);
            s32 cursorRow = *(s16 *)(list + 0xa4);
            s32 columnCount = *(s16 *)(list + 0x9e);
            selectionIndex = columnCount * (scrollRow + cursorRow) + (scrollColumn + cursorColumn);
        }
        return UiObj_SendControlEvent(parent, eventCode, selectionIndex);
    }
    return 0;
}
