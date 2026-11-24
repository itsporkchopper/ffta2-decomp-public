#include "types.h"
typedef struct { u16 a, b, c; } Pt;
typedef struct {
    u8 pad[0x10];
    s16 projectedX, projectedY, projectedZ;
    s16 cachedWorldX, cachedWorldHeight, cachedWorldZ;
    s16 worldX, worldHeight, worldZ;
} N;
extern void Map_ProjectWorldPositionVector(void *a, void *b);
extern s32 func_0208fb5c(void *a);
void ItemIconInstance_UpdateProjectedPosition(N *instance)
{
    if (instance->cachedWorldX == instance->worldX && instance->cachedWorldHeight == instance->worldHeight && instance->cachedWorldZ == instance->worldZ) return;
    Map_ProjectWorldPositionVector(&instance->projectedX, &instance->worldX);
    instance->projectedZ += func_0208fb5c(&instance->worldX);
    *(Pt *)&instance->cachedWorldX = *(Pt *)&instance->worldX;
}
