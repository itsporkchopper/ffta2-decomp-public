#include "types.h"
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MapCursor_SetMode(u32 mode);
extern void MapCursor_SetSuspended(s32 suspended);
void MapCursor_Init(u8 *cursor) {
    MI_CpuFill8(cursor, 0, 0x1c);
    cursor[2] = 8;
    cursor[4] = 1;
    cursor[5] = 0;
    *(s32 *)(cursor + 0x18) = 0;
    MapCursor_SetMode(0);
    MapCursor_SetSuspended(1);
}
