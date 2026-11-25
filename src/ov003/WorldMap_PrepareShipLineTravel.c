#include "types.h"
typedef struct { s16 x; s16 y; } T;
typedef struct { u8 pad0[4]; s32 x; s32 y; u8 pad1[0x50 - 0xc]; s32 z; } P;
typedef struct {
    u8 pad0[0xd8 - 0x0]; u8 *tbl;
    u8 pad1[0xec - 0xdc]; s32 ox; s32 oy;
    u8 pad2[0x1bc - 0xf4]; P *p; P *q;
} S;
extern S *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(u32 a);
extern void WorldMap_ClampScrollOffsetToCursorX(void);
extern void WorldMap_ClampScrollOffset(void);
void WorldMap_PrepareShipLineTravel(void)
{
    s32 k = (SaveData_GetByteVariable(0x16) == 9) ? 10 : 9;
    s32 v = gWorldMapAreaPointIndices[k];
    T *t = (T *)(gWorldMap->tbl + 8);
    gWorldMap->q->x = t[v].x << 12;
    gWorldMap->p->x = gWorldMap->q->x;
    gWorldMap->q->y = t[v].y << 12;
    gWorldMap->p->y = gWorldMap->q->y;
    gWorldMap->p->z = 0;
    gWorldMap->ox = (t[v].x + 0x80) << 12;
    gWorldMap->oy = 0;
    WorldMap_ClampScrollOffsetToCursorX();
    WorldMap_ClampScrollOffset();
}
