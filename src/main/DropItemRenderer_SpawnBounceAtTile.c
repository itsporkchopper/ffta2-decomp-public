#include "types.h"
typedef struct { u8 pad[0x10]; s16 worldX, worldHeight, worldZ; u8 pad2[0x1a]; void *animationTask; void *renderer; } E;
extern E *DropItemRenderer_CreateInstance(void *o);
extern void Map_GetTileSurfaceWorldPosition(void *a, void *b, void *c, s32 d, s32 e);
extern u8 *Task_Create(s32 a, void *fn, s32 b, s32 c);
extern void DropItemRenderer_RunBounceTask(void *);
s32 DropItemRenderer_SpawnBounceAtTile(void *renderer, s32 tileX, s32 tileY)
{
    E *instance = DropItemRenderer_CreateInstance(renderer);
    u8 *bounceTask;
    if (instance == 0) return 0;
    Map_GetTileSurfaceWorldPosition(&instance->worldX, &instance->worldHeight, &instance->worldZ, tileX, tileY);
    bounceTask = Task_Create(5, DropItemRenderer_RunBounceTask, 0x1000, 0xa9);
    instance->animationTask = bounceTask;
    *(void **)(bounceTask + 8) = instance;
    instance->renderer = renderer;
    return 1;
}
