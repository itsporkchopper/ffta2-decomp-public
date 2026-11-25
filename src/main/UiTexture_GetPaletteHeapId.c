#include "types.h"
u32 UiTexture_GetPaletteHeapId(u32 k) {
    switch (k) {
    case 4: return 0xc;
    case 1: return 0xe;
    default: return 9;
    }
}
