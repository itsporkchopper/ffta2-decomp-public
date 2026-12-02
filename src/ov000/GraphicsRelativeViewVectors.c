#include "graphics_overlay_view_tables.h"

// linker-alias: gGraphicsMapRelativeViewUpTemplate gGraphicsMapRelativeViewEyeTemplate 12 .rodata
// linker-alias: gGraphicsProjectionOffsetViewEyeTemplate gGraphicsMapRelativeViewEyeTemplate 24 .rodata
// linker-alias: gGraphicsProjectionOffsetViewUpTemplate gGraphicsMapRelativeViewEyeTemplate 36 .rodata
const GraphicsViewVector gGraphicsMapRelativeViewEyeTemplate[4] = {
    { 0x0, 0x0, 0x80000 },
    { 0x0, -0x1000, 0x0 },
    { 0x0, 0x0, 0x80000 },
    { 0x0, -0x1000, 0x0 },
};
