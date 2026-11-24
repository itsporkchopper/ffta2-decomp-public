#include "types.h"
extern u8 gMapCursorCoreState[];
extern void MapCursor_Disable(void *p);
void MapCursor_DisableGlobal(void) {
    MapCursor_Disable(gMapCursorCoreState);
}
