#include "map_projection.h"
#include "sprite_instance.h"

typedef struct {
    u8 pad[0x10];
    SpriteInstanceVec3 projectedPosition;
    SpriteInstanceVec3 cachedWorldPosition;
    SpriteInstanceVec3 worldPosition;
} ItemIconInstancePosition;


void ItemIconInstance_UpdateProjectedPosition(ItemIconInstancePosition *instance)
{
    if (instance->cachedWorldPosition.x == instance->worldPosition.x
        && instance->cachedWorldPosition.y == instance->worldPosition.y
        && instance->cachedWorldPosition.z == instance->worldPosition.z) return;
    Map_ProjectWorldPositionVector(instance->projectedPosition.components, instance->worldPosition.components);
    instance->projectedPosition.z += Map_GetWorldPositionDepthOffsetThunk(instance->worldPosition.components);
    instance->cachedWorldPosition = instance->worldPosition;
}
