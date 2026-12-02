#include "types.h"
typedef struct { u8 pad[8]; s32 referenceCount; u32 iconKey; s32 textureAddress; } E;
typedef struct { u8 pad[0x100]; void *pendingResources; void *loadedResources; } S;
extern E *List_FindByKey(void *node, u32 key);
extern void *List_Remove(void *l, E *node);
extern void TextureHeap_Free(s32 address);
void ItemIconRenderer_ReleaseResource(S *renderer, u32 iconKey)
{
    E *resource = List_FindByKey(renderer->pendingResources, iconKey);
    if (resource != 0) {
        resource->referenceCount--;
        return;
    }
    resource = List_FindByKey(renderer->loadedResources, iconKey);
    resource->referenceCount--;
    if (resource->referenceCount > 0) return;
    renderer->loadedResources = List_Remove(renderer->loadedResources, resource);
    if (resource->textureAddress == -1) return;
    TextureHeap_Free(resource->textureAddress);
}
