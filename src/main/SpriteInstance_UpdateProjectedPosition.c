#include "types.h"

typedef struct { s16 x, y, z; } V;
typedef struct {
    u8 p0[0x14]; V worldPosition; V previousWorldPosition; V projectedPosition; s16 f26[4]; u8 p1[0x42 - 0x2e]; u16 cachedResourceId;
    u8 p2[0x4c - 0x44]; s32 (*positionCallback)(void *, void *); void *callbackData;
} L;
typedef struct {
    u8 p0[0x144]; u32 f144; u16 f148_pad; u8 p1[0x148 - 0x148]; u8 p2[0];
} A;

extern s16 gSpriteInstanceFirstDepthCornerXOffset[];
extern s16 gSpriteInstanceDepthCornerOffsetTail[];
extern s16 Map_GetSurfaceHeightAtWorldPosition(s32 a, s32 b);
extern void Map_ProjectWorldPositionVector(void *dst, void *src);
extern s32 Map_GetWorldPositionDepthOffsetThunk(void *v);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void SpriteInstance_UpdateProjectedPosition(u8 *animation, L *instance)
{
    struct { s32 saved; V v4; V va; V v10; V v16; V v1c; } l;
    s32 r4 = (*(u32 *)(animation + 0x144) & 0x80000) != 0;
    s32 preserveDepth = 0;

    if (instance->worldPosition.x == instance->previousWorldPosition.x && instance->worldPosition.z == instance->previousWorldPosition.z && instance->worldPosition.y == instance->previousWorldPosition.y
        && instance->cachedResourceId == *(u16 *)(animation + 0x148)) {
        goto end;
    }
    if (instance->positionCallback != 0) {
        s32 callbackStatus = instance->positionCallback(instance, instance->callbackData);
        if (callbackStatus < 0) {
            return;
        }
        if (callbackStatus > 0) {
            preserveDepth = 1;
        }
    }
    l.saved = instance->projectedPosition.z;
    if (r4 == 0) {
        u32 resourceId = *(u16 *)(animation + 0x148);
        if (resourceId == 0x64 || resourceId == 0x129) {
            l.v1c.x = instance->worldPosition.x;
            l.v1c.z = instance->worldPosition.z;
            l.v10 = instance->worldPosition;
            l.v1c.y = Map_GetSurfaceHeightAtWorldPosition(instance->worldPosition.x, instance->worldPosition.z);
            if (((volatile V *)&l.v1c)->y > instance->worldPosition.y || *(u16 *)(animation + 0x148) == 0x129) {
                if (*(u16 *)(animation + 0x148) != 0x64) {
                    l.v1c.y = ((volatile V *)&l.v1c)->y - 0x10;
                }
                l.v10.y = ((volatile V *)&l.v1c)->y;
            } else {
                l.v1c.y = instance->worldPosition.y;
                l.v10.y = instance->worldPosition.y;
                if (*(u16 *)(animation + 0x148) == 0x129) {
                    l.v1c.y = ((volatile V *)&l.v1c)->y - 0x10;
                }
            }
            Map_ProjectWorldPositionVector(&instance->projectedPosition, &l.v1c);
            Map_ProjectWorldPositionVector(&l.v16, &l.v10);
            instance->projectedPosition.z = l.v16.z + Map_GetWorldPositionDepthOffsetThunk(&l.v10);
        } else {
            l.v1c.x = instance->worldPosition.x;
            l.v1c.z = instance->worldPosition.z;
            l.v1c.y = Map_GetSurfaceHeightAtWorldPosition(instance->worldPosition.x, instance->worldPosition.z);
            if (l.v1c.y < instance->worldPosition.y) {
                l.v1c.y = instance->worldPosition.y;
            }
            Map_ProjectWorldPositionVector(&instance->projectedPosition, &instance->worldPosition);
            Map_ProjectWorldPositionVector(&l.v16, &l.v1c);
            instance->projectedPosition.z = l.v16.z + Map_GetWorldPositionDepthOffsetThunk(&l.v1c);
        }
    } else {
        u32 i;
        l.va.x = instance->worldPosition.x + 0x20;
        l.va.z = instance->worldPosition.z + 0x20;
        l.va.y = instance->worldPosition.y;
        Map_ProjectWorldPositionVector(&instance->projectedPosition, &instance->worldPosition);
        Map_ProjectWorldPositionVector(&l.v4, &l.va);
        instance->projectedPosition.z = l.v4.z + Map_GetWorldPositionDepthOffsetThunk(&instance->worldPosition);
        i = 0;
        goto lc;
lb:
            l.va.x = instance->worldPosition.x + gSpriteInstanceFirstDepthCornerXOffset[i * 2];
            l.va.z = instance->worldPosition.z + gSpriteInstanceDepthCornerOffsetTail[i * 2];
            Map_ProjectWorldPositionVector(&l.v4, &l.va);
            l.v4.z = l.v4.z + Map_GetWorldPositionDepthOffsetThunk(&l.va);
            instance->f26[i] = l.v4.z;
            i++;
lc:
            if (i < 4) goto lb;
    }
    instance->previousWorldPosition.x = instance->worldPosition.x;
    instance->previousWorldPosition.y = instance->worldPosition.y;
    instance->previousWorldPosition.z = instance->worldPosition.z;
    if (preserveDepth != 0) {
        instance->projectedPosition.z = l.saved;
    }
end:
    instance->cachedResourceId = *(u16 *)(animation + 0x148);
}
