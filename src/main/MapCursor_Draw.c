#include "types.h"
extern u8 gMapCursorCoreState[];
extern const s8 gMapCursorBobOffsets[];
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void MapCursor_DrawTexture(void *p);
void MapCursor_Draw(u8 *self) {
    s16 a, b, c;
    s32 v[3];
    if (self[4] == 0) return;
    if (self[3] != 0) return;
    if (self[0] == 0 || self[0] == 3) return;
    Map_ProjectTileSurfacePosition(&a, &b, &c, self[6], self[8]);
    b = b - (gMapCursorBobOffsets[self[1] >> 1] + 0x28);
    v[0] = a;
    v[1] = b;
    v[2] = c;
    MapCursor_DrawTexture(v);
}
