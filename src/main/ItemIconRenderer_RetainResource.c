#include "types.h"
typedef struct { u8 pad[8]; s32 referenceCount; s32 iconKey; s32 textureAddress; s32 paletteAddress; } E;
typedef struct { u8 pad[0x100]; void *pendingResources; void *loadedResources; } S;
extern E *List_FindByKey(void *node, u32 key);
extern E *ItemIconRenderer_FindFreeResource(S *resources);
extern void *List_Append(void *l, E *node);
s32 ItemIconRenderer_RetainResource(S *renderer, u32 iconKey)
{
    E *resource = List_FindByKey(renderer->loadedResources, iconKey);
    if (resource != 0) {
        resource->referenceCount++;
        return 1;
    }
    resource = List_FindByKey(renderer->pendingResources, iconKey);
    if (resource != 0) {
        resource->referenceCount++;
        return 1;
    }
    if (iconKey == 0) return 0;
    resource = ItemIconRenderer_FindFreeResource(renderer);
    if (resource == 0) return 0;
    resource->referenceCount++;
    resource->iconKey = iconKey;
    resource->textureAddress = 0x1f;
    resource->paletteAddress = 0x1f;
    renderer->pendingResources = List_Append(renderer->pendingResources, resource);
    return 1;
}
