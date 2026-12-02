#include "types.h"

extern s32 gMapResourceLayerQuadSectionTagStorage;
extern s32 gMapResourcePanelSectionTagStorage;
extern s32 gMapResourceTextureSectionTagStorage;
extern s32 gMapResourcePaletteSectionTagStorage;
extern s32 gMapResourceAnimationSectionTagStorage;
extern s32 gMapResourceBackSectionTagStorage;
extern s32 gMapResourceClipSectionTagStorage;

const s32 *gMapResourceSectionTags[7] = {
    &gMapResourceLayerQuadSectionTagStorage,
    &gMapResourcePanelSectionTagStorage,
    &gMapResourceTextureSectionTagStorage,
    &gMapResourcePaletteSectionTagStorage,
    &gMapResourceAnimationSectionTagStorage,
    &gMapResourceBackSectionTagStorage,
    &gMapResourceClipSectionTagStorage,
};

s32 Map_FindResourceSectionType(s32 *p)
{
    s32 i = 0;
    goto cond;
body:
    if (*(volatile s32 *)p == *gMapResourceSectionTags[i]) return i;
    i++;
cond:
    if (i < 7) goto body;
    return -1;
}
