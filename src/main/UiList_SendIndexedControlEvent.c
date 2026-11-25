#include "types.h"

extern s32 UiObj_SendControlEvent(void *p, s32 a, s32 b);

s32 UiList_SendIndexedControlEvent(u8 *list, s32 eventCode)
{
    u8 *parent;
    s32 selectionIndex;
    if (list != 0 && (parent = *(u8 **)(list + 0x80)) != 0) {
        if (list == 0) {
            selectionIndex = 0;
        } else {
            s32 column = *(s16 *)(list + 0xa8);
            s32 columnOffset = *(s16 *)(list + 0xa2);
            s32 row = *(s16 *)(list + 0xa6);
            s32 rowOffset = *(s16 *)(list + 0xa4);
            s32 columnCount = *(s16 *)(list + 0x9e);
            selectionIndex = columnCount * (row + rowOffset) + (column + columnOffset);
        }
        return UiObj_SendControlEvent(parent, eventCode, selectionIndex);
    }
    return 0;
}
