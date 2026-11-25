#include "types.h"

typedef struct { s16 x, y; } P;
typedef struct { u8 pad[4]; s32 f4, f8; } D;
typedef struct G {
    u8 pad0[0xd8]; u8 *fd8;
    u8 pad1[0x1bc - 0xdc]; D *f1bc;
} G;
extern G *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];

void WorldMap_MoveCursorToArea(s32 a)
{
    s32 i = gWorldMapAreaPointIndices[a];
    u8 *b = gWorldMap->fd8 + 8;
    D *d = gWorldMap->f1bc;
    P *p = (P *)b + i;
    d->f4 = *(s16 *)(b + (i << 2)) << 12;
    gWorldMap->f1bc->f8 = p->y << 12;
}
