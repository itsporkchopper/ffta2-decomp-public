#include "types.h"
extern u8 gMapCursorCoreState[];
extern void MapCursor_Draw(void *p);
void MapCursor_DrawGlobal(void) {
    MapCursor_Draw(gMapCursorCoreState);
}
