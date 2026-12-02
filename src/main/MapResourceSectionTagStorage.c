#include "types.h"

// linker-alias: gMapResourcePanelSectionTagStorage gMapResourceLayerQuadSectionTagStorage 0x8 .data
// linker-alias: gMapResourceTextureSectionTagStorage gMapResourceLayerQuadSectionTagStorage 0x10 .data
// linker-alias: gMapResourcePaletteSectionTagStorage gMapResourceLayerQuadSectionTagStorage 0x18 .data
// linker-alias: gMapResourceAnimationSectionTagStorage gMapResourceLayerQuadSectionTagStorage 0x20 .data
// linker-alias: gMapResourceBackSectionTagStorage gMapResourceLayerQuadSectionTagStorage 0x28 .data
// linker-alias: gMapResourceClipSectionTagStorage gMapResourceLayerQuadSectionTagStorage 0x30 .data

typedef struct {
    s32 tag;
    u8 reserved[4];
} MapResourceSectionTag;

MapResourceSectionTag gMapResourceLayerQuadSectionTagStorage[7] = {
    { 0x53545250, { 0, 0, 0, 0 } },
    { 0x4c4e4150, { 0, 0, 0, 0 } },
    { 0x20584554, { 0, 0, 0, 0 } },
    { 0x54544c50, { 0, 0, 0, 0 } },
    { 0x4d494e41, { 0, 0, 0, 0 } },
    { 0x4b434142, { 0, 0, 0, 0 } },
    { 0x50494c43, { 0, 0, 0, 0 } },
};
