#include "types.h"
extern u8 gMapCursorCoreState[];
void MapCursor_SetMoveCallback(s32 v) {
    *(s32 *)(gMapCursorCoreState + 0x18) = v;
}
