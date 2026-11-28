#include "types.h"
extern u8 gMapCursorCoreState[];
void MapCursor_SetWrapEnabled(u32 wrapEnabled) {
    gMapCursorCoreState[5] = wrapEnabled;
}
