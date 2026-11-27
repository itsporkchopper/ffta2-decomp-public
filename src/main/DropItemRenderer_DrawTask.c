#include "types.h"
typedef struct { u16 a, b, c; } Pt;
typedef struct N {
    struct N *next;
    u8 pad4[0xc];
    s16 worldX, worldHeight, worldZ;
    s16 cachedWorldX, cachedWorldHeight, cachedWorldZ;
    s16 projectedX, projectedY, projectedZ;
    u32 scaleX, scaleY;
    s16 depthOffset;
    u8 alpha;
} N;
typedef struct { u8 pad[0xe0]; s32 frameRuntime; u32 pad2; N *instances; } S;
typedef struct { u8 pad[8]; S *renderer; } O;
extern void Map_ProjectWorldPositionVector(void *a, void *b);
extern s32 Map_GetWorldPositionDepthOffsetThunk(void *a);
extern s32 Graphics_AdvancePolygonId(void);
extern void SpriteFrame_DrawTransformed(s32 h, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h2, s32 i, s32 j, s32 k, s32 l, s32 m, s32 n, s32 o, s32 p);
void DropItemRenderer_DrawTask(O *task)
{
    S *renderer = task->renderer;
    N *instance = renderer->instances;
    goto cond;
body:
    {
        if (instance->worldX != instance->cachedWorldX || instance->worldHeight != instance->cachedWorldHeight || instance->worldZ != instance->cachedWorldZ) {
            *(Pt *)&instance->cachedWorldX = *(Pt *)&instance->worldX;
            Map_ProjectWorldPositionVector(&instance->projectedX, &instance->worldX);
            instance->projectedZ += Map_GetWorldPositionDepthOffsetThunk(&instance->worldX);
        }
        SpriteFrame_DrawTransformed(renderer->frameRuntime, 0, instance->projectedX, instance->projectedY, instance->projectedZ, instance->scaleX, instance->scaleY, 1, 0, Graphics_AdvancePolygonId(), instance->alpha, 0, 0, 0, -3, 0x7fff, instance->depthOffset);
        instance = instance->next;
    }
cond:
    if (instance != 0) goto body;
}
