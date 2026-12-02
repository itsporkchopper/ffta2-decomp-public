#include "map_projection.h"
#include "sprite_instance.h"

typedef struct DropItemInstance {
    struct DropItemInstance *next;
    u8 pad4[0xc];
    SpriteInstanceVec3 worldPosition;
    SpriteInstanceVec3 cachedWorldPosition;
    SpriteInstanceVec3 projectedPosition;
    u32 scaleX, scaleY;
    s16 depthOffset;
    u8 alpha;
} DropItemInstance;
typedef struct { u8 pad[0xe0]; s32 frameRuntime; u32 pad2; DropItemInstance *instances; } S;
typedef struct { u8 pad[8]; S *renderer; } O;
extern s32 Graphics_AdvancePolygonId(void);
extern void SpriteFrame_DrawTransformed(s32 frameSet, s32 frameId, s32 drawX, s32 drawY, s32 drawZ, s32 scaleX, s32 scaleY, s32 flags, s32 h2, s32 i, s32 j, s32 k, s32 pieceDepths, s32 rotation, s32 n, s32 color, s32 depthOffset);
void DropItemRenderer_DrawTask(O *task)
{
    S *renderer = task->renderer;
    DropItemInstance *instance = renderer->instances;
    goto cond;
body:
    {
        if (instance->worldPosition.x != instance->cachedWorldPosition.x
            || instance->worldPosition.y != instance->cachedWorldPosition.y
            || instance->worldPosition.z != instance->cachedWorldPosition.z) {
            instance->cachedWorldPosition = instance->worldPosition;
            Map_ProjectWorldPositionVector(instance->projectedPosition.components, instance->worldPosition.components);
            instance->projectedPosition.z += Map_GetWorldPositionDepthOffsetThunk(instance->worldPosition.components);
        }
        SpriteFrame_DrawTransformed(renderer->frameRuntime, 0, instance->projectedPosition.x, instance->projectedPosition.y, instance->projectedPosition.z, instance->scaleX, instance->scaleY, 1, 0, Graphics_AdvancePolygonId(), instance->alpha, 0, 0, 0, -3, 0x7fff, instance->depthOffset);
        instance = instance->next;
    }
cond:
    if (instance != 0) goto body;
}
