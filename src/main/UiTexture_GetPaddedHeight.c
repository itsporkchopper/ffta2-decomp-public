#include "types.h"
u32 UiTexture_GetPaddedHeight(u16 *o) {
    u32 v;
    if (o == 0) {
        return 0;
    }
    v = o[2];
    if (v <= 8) return 8;
    if (v <= 0x10) return 0x10;
    if (v <= 0x20) return 0x20;
    if (v <= 0x40) return 0x40;
    if (v <= 0x80) return 0x80;
    if (v <= 0x100) return 0x100;
    if (v <= 0x200) return 0x200;
    if (v <= 0x400) return 0x400;
    return 0;
}
