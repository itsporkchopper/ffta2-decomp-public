#include "types.h"
extern u8 gMapCursorCoreState[];
void MapCursor_SetWrapEnabled(u32 v) {
    gMapCursorCoreState[5] = v;
}
