#include "types.h"
extern u8 gMapCursorCoreState[];
u32 MapCursor_GetMode(void) {
    return gMapCursorCoreState[0];
}
