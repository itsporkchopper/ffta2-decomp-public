#include "types.h"
u32 UiTexture_GetPaletteHeapId(u32 selector) {
    switch (selector) {
    case 4: return 0xc;
    case 1: return 0xe;
    default: return 9;
    }
}
