#include "types.h"

typedef struct { u8 p0[4]; s32 x; s32 y; } O;
typedef struct { u8 pad[0x1bc]; O *a; O *b; u8 pad2[0x2d8 - 0x1c4]; s32 r; } G;
extern G *gWorldMap;
extern s32 WorldMap_GetDirectionSequence(float a, float b, float c, float d);

void WorldMap_FaceMarkerTowardCursor(void)
{
    O *a = gWorldMap->a;
    O *b = gWorldMap->b;
    float w = a->x;
    float x = a->y;
    float y = b->x;
    float z = b->y;
    gWorldMap->r = WorldMap_GetDirectionSequence(w, x, y, z);
}
