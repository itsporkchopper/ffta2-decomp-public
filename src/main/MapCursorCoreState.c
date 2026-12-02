#include "map_projection.h"

typedef s32 (*MapCursorMoveCallback)(void);

typedef struct {
    u8 mode;
    u8 bobCounter;
    u8 panSpeed;
    u8 suspended;
    u8 enabled;
    u8 wrapEnabled;
    u8 tileX;
    u8 unknown07;
    u8 tileY;
    u8 unknown09;
    s16 minViewX;
    s16 minViewY;
    s16 maxViewX;
    s16 maxViewY;
    u8 minTileX;
    u8 minTileY;
    u8 maxTileX;
    u8 maxTileY;
    u8 unknown16[2];
    MapCursorMoveCallback moveCallback;
} MapCursorState;

typedef struct {
    u8 taskHeader[8];
    u32 phase;
} MapCursorUpdateTask;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} MapCursorDrawPosition;

MapCursorState gMapCursorCoreState;
const s8 gMapCursorBobOffsets[24] = {
    0, 0, 0, 0, 0, 0, 1, 1,
    2, 2, 3, 3, 4, 4, 4, 5,
    5, 6, 6, 6, 3, 0, 0, 0,
};

extern void MapCursor_Init(u8 *cursor);
extern void MapCursor_InitForMap(u8 *cursor);
extern void MapCursor_Update(u8 *cursor);
extern void MapCursor_Disable(u8 *cursor);
extern void MapCursor_DrawTexture(MapCursorDrawPosition *position);

extern s32 Map_IsLoaded(void);
extern s32 Map_GetViewPosition(s16 *x, s16 *y);
extern u8 Map_GetTileHeight(s32 tileX, s32 tileY);
extern BOOL Map_SetCursorTile(u8 tileX, u8 tileY);
extern void Map_SetCursorTileDrawEnabled(u8 enabled);

void MapCursor_UpdateTask(MapCursorUpdateTask *task)
{
    switch (task->phase) {
    case 0:
        MapCursor_Init((u8 *)&gMapCursorCoreState);
        task->phase = 1;
        break;
    case 1:
        if (Map_IsLoaded() == 0) return;
        MapCursor_InitForMap((u8 *)&gMapCursorCoreState);
        task->phase = 2;
        break;
    case 2:
        MapCursor_Update((u8 *)&gMapCursorCoreState);
        break;
    }
}

void MapCursor_Draw(MapCursorState *cursor)
{
    s16 projectedX, projectedY, projectedDepth;
    MapCursorDrawPosition drawPosition;

    if (cursor->enabled == 0) return;
    if (cursor->suspended != 0) return;
    if (cursor->mode == 0 || cursor->mode == 3) return;
    Map_ProjectTileSurfacePosition(&projectedX, &projectedY, &projectedDepth, cursor->tileX, cursor->tileY);
    projectedY = projectedY - (gMapCursorBobOffsets[cursor->bobCounter >> 1] + 0x28);
    drawPosition.x = projectedX;
    drawPosition.y = projectedY;
    drawPosition.z = projectedDepth;
    MapCursor_DrawTexture(&drawPosition);
}

void MapCursor_DrawGlobal(void)
{
    MapCursor_Draw(&gMapCursorCoreState);
}

void MapCursor_DisableGlobal(void)
{
    MapCursor_Disable((u8 *)&gMapCursorCoreState);
}

void MapCursor_SetSuspended(s32 suspended)
{
    u32 isSuspended = (suspended != 0);
    gMapCursorCoreState.suspended = isSuspended;
    if ((isSuspended & 0xff) == 0) return;
    Map_SetCursorTileDrawEnabled(0);
}

void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut)
{
    MapCursorState *cursor = &gMapCursorCoreState;
    if (tileXOut != 0) *tileXOut = (s8)cursor->tileX;
    if (tileYOut != 0) *tileYOut = (s8)cursor->tileY;
    if (tileHeightOut == 0) return;
    *tileHeightOut = Map_GetTileHeight(cursor->tileX, cursor->tileY);
}

void MapCursor_SetTilePosition(u32 tileX, u32 tileY)
{
    gMapCursorCoreState.tileX = tileX;
    Map_SetCursorTile(gMapCursorCoreState.tileX, gMapCursorCoreState.tileY = tileY);
}

void MapCursor_GetScreenPosition(s16 *screenXOut, s16 *screenYOut)
{
    s16 projectedX, projectedY, projectedDepth, viewX, viewY;
    Map_ProjectTileSurfacePosition(&projectedX, &projectedY, &projectedDepth, gMapCursorCoreState.tileX, gMapCursorCoreState.tileY);
    Map_GetViewPosition(&viewX, &viewY);
    projectedX = projectedX - viewX;
    projectedY = projectedY - viewY;
    if (screenXOut != 0) *screenXOut = projectedX;
    if (screenYOut != 0) *screenYOut = projectedY;
}

u32 MapCursor_GetMode(void)
{
    return gMapCursorCoreState.mode;
}

void MapCursor_SetMode(u32 mode)
{
    gMapCursorCoreState.mode = mode;
    if (mode == 0 || mode == 3) {
        Map_SetCursorTileDrawEnabled(0);
    } else {
        Map_SetCursorTileDrawEnabled(1);
    }
}

void MapCursor_InitForCurrentMap(void)
{
    MapCursor_InitForMap((u8 *)&gMapCursorCoreState);
}

void MapCursor_SetWrapEnabled(u32 wrapEnabled)
{
    gMapCursorCoreState.wrapEnabled = wrapEnabled;
}

void MapCursor_SetMoveCallback(MapCursorMoveCallback callback)
{
    gMapCursorCoreState.moveCallback = callback;
}
