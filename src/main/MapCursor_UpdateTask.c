#include "types.h"
extern u8 gMapCursorCoreState[];
extern void MapCursor_Init(void *p);
extern s32 Map_IsLoaded(void);
extern void MapCursor_InitForMap(void *p);
extern void MapCursor_Update(void *p);
void MapCursor_UpdateTask(u8 *self) {
    switch (*(s32 *)(self + 8)) {
    case 0:
        MapCursor_Init(gMapCursorCoreState);
        *(s32 *)(self + 8) = 1;
        break;
    case 1:
        if (Map_IsLoaded() == 0) return;
        MapCursor_InitForMap(gMapCursorCoreState);
        *(s32 *)(self + 8) = 2;
        break;
    case 2:
        MapCursor_Update(gMapCursorCoreState);
        break;
    }
}
