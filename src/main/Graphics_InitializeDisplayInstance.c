#include "types.h"
typedef struct { u16 p[3]; u16 paletteSizeBlocks16; } DisplayResourceHeader;
extern void Graphics_QueueDisplayTextureUpload(void *h, u32 x);
extern void Graphics_QueueDisplayPaletteUpload(void *h, u32 x);
extern void Graphics_BuildDisplayInstanceNodes(u32 *o, u32 x);
void Graphics_InitializeDisplayInstance(u32 *displayInstance, u32 nodeResource, DisplayResourceHeader *entryResource, u32 textureAllocation, u32 paletteAllocation)
{
    displayInstance[1] = nodeResource;
    displayInstance[0] = (u32)entryResource;
    displayInstance[2] = (u32)(displayInstance + 8);
    displayInstance[5] = paletteAllocation;
    displayInstance[4] = textureAllocation;
    Graphics_QueueDisplayTextureUpload(entryResource, textureAllocation);
    Graphics_QueueDisplayPaletteUpload(entryResource, displayInstance[5]);
    Graphics_BuildDisplayInstanceNodes(displayInstance, paletteAllocation + entryResource->paletteSizeBlocks16 * 16);
}
