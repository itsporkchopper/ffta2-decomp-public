#include "types.h"
typedef struct { u8 pad[0xc]; u32 iconKey; } N;
typedef struct { u8 pad[0x104]; N *loadedResources; u32 pad2; s32 paletteAddress; void *drawTask; void *loadTask; } S;
extern void ItemIconRenderer_ReleaseResource(S *renderer, u32 iconKey);
extern void Task_Kill(void *task);
extern void PaletteHeap_Free(s32 address);
void ItemIconRenderer_Destroy(S *renderer)
{
    goto cond;
body:
    ItemIconRenderer_ReleaseResource(renderer, (u16)renderer->loadedResources->iconKey);
cond:
    if (renderer->loadedResources != 0) goto body;
    if (renderer->loadTask != 0) Task_Kill(renderer->loadTask);
    if (renderer->drawTask != 0) Task_Kill(renderer->drawTask);
    if (renderer->paletteAddress == -1) return;
    PaletteHeap_Free(renderer->paletteAddress);
}
