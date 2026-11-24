#include "types.h"
extern u8 gMapCursorCoreState[];
extern void MapCursor_InitForMap(void *p);
void MapCursor_InitForCurrentMap(void) {
    MapCursor_InitForMap(gMapCursorCoreState);
}
