#include "types.h"
extern u8 gMapCursorCoreState[];
extern const s8 gMapCursorBobOffsets[];
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void MapCursor_DrawTexture(void *p);
void MapCursor_Draw(u8 *cursor) {
    s16 projectedX, projectedY, projectedZ;
    s32 drawPosition[3];
    if (cursor[4] == 0) return;
    if (cursor[3] != 0) return;
    if (cursor[0] == 0 || cursor[0] == 3) return;
    Map_ProjectTileSurfacePosition(&projectedX, &projectedY, &projectedZ, cursor[6], cursor[8]);
    projectedY = projectedY - (gMapCursorBobOffsets[cursor[1] >> 1] + 0x28);
    drawPosition[0] = projectedX;
    drawPosition[1] = projectedY;
    drawPosition[2] = projectedZ;
    MapCursor_DrawTexture(drawPosition);
}
