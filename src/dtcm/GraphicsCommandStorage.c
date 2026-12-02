#include "graphics_command_storage.h"

// linker-alias: gGraphicsBufferSwapPendingState gGraphicsForcedPolygonFogOverride 0x4 .bss
// linker-alias: gGraphicsCommandContext gGraphicsForcedPolygonFogOverride 0x8 .bss
// linker-alias: gGraphicsClippedQuadProjectionMatrix gGraphicsForcedPolygonFogOverride 0xc .bss
// linker-alias: gGraphicsOffsetQuadProjectionMatrix gGraphicsForcedPolygonFogOverride 0x4c .bss
// linker-alias: gGraphicsProjectionScratchMatrix gGraphicsForcedPolygonFogOverride 0x8c .bss
// linker-alias: gGraphicsToonTable gGraphicsForcedPolygonFogOverride 0xcc .bss
// linker-alias: gGraphicsCommandTrailer gGraphicsForcedPolygonFogOverride 0x10c .bss
// linker-alias: gGraphicsCommandTemplateHeader gGraphicsForcedPolygonFogOverride 0x114 .bss
// linker-alias: gGraphicsCommandTemplateBody gGraphicsForcedPolygonFogOverride 0x128 .bss
// linker-alias: gGraphicsDepthScaledViewMatrix gGraphicsForcedPolygonFogOverride 0x16c .bss
// linker-alias: gGraphicsDefaultProjectionMatrix gGraphicsForcedPolygonFogOverride 0x19c .bss
// linker-alias: gGraphicsQuadViewMatrix gGraphicsForcedPolygonFogOverride 0x1dc .bss
// linker-alias: gGraphicsCenteredQuadProjectionMatrix gGraphicsForcedPolygonFogOverride 0x20c .bss
// linker-alias: gGraphicsNormalizedThirdColumn gGraphicsForcedPolygonFogOverride 0x24c .bss
// linker-alias: gGraphicsNormalizedSecondColumn gGraphicsForcedPolygonFogOverride 0x258 .bss
// linker-alias: gGraphicsNormalizedSecondColumnUnreferencedStorage gGraphicsForcedPolygonFogOverride 0x25e .bss
// linker-alias: gGraphicsNormalizedFirstColumn gGraphicsForcedPolygonFogOverride 0x260 .bss
// linker-alias: gGraphicsNormalizedFirstColumnUnreferencedStorage gGraphicsForcedPolygonFogOverride 0x266 .bss
GraphicsCommandStorage gGraphicsForcedPolygonFogOverride;
