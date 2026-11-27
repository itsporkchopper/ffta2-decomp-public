#include "types.h"
typedef struct { u8 mode, bobCounter, panSpeed, suspended, enabled, wrapEnabled; s8 tileX; u8 f7; s8 tileY; u8 pad[15]; s32 (*moveCallback)(void); } D14;
extern D14 gMapCursorCoreState;
extern s32 Map_GetTileHeight(u32 a, u32 b);
void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut) {
    D14 *cursor = &gMapCursorCoreState;
    if (tileXOut != 0) *tileXOut = cursor->tileX;
    if (tileYOut != 0) *tileYOut = cursor->tileY;
    if (tileHeightOut == 0) return;
    *tileHeightOut = Map_GetTileHeight((u8)cursor->tileX, (u8)cursor->tileY);
}
