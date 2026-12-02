#include "graphics_overlay_view_tables.h"

// linker-alias: gGraphicsQuadViewUpVector gGraphicsQuadViewEyePosition 12 .rodata
// linker-alias: gGraphicsDepthScaledViewEyePosition gGraphicsQuadViewEyePosition 24 .rodata
// linker-alias: gGraphicsDepthScaledViewUpVector gGraphicsQuadViewEyePosition 36 .rodata
const GraphicsViewVector gGraphicsQuadViewEyePosition[4] = {
    { 0x0, 0x0, 0x80000 },
    { 0x0, 0x1000, 0x0 },
    { 0x0, 0x0, 0x80000 },
    { 0x0, 0x1000, 0x0 },
};
