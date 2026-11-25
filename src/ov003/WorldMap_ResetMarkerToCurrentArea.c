#include "types.h"

typedef struct Pt { s16 x; s16 y; } Pt;
typedef struct V { u32 pad; s32 x; s32 y; } V;
typedef struct D { u8 pad[8]; Pt pts[1]; } D;
typedef struct G { u8 pad0[0xd8]; D *d; u8 pad1[0x1c0 - 0xdc]; V *v; } G;
extern G *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(s32 n);

void WorldMap_ResetMarkerToCurrentArea(void)
{
    s32 i = gWorldMapAreaPointIndices[SaveData_GetByteVariable(0x16)];
    G *g = gWorldMap;
    V *v = g->v;
    Pt *pts = g->d->pts;
    Pt *q;
    v->x = pts[i].x << 12;
    q = &pts[i];
    gWorldMap->v->y = q->y << 12;
}
