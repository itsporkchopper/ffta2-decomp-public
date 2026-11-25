#include "types.h"
s32 UiTexture_GetPixelHeapId(u32 k) {
    switch (k) {
    case 2: return 8;
    case 3: return 1;
    case 4: return 0xb;
    case 1: return 0xd;
    default: return -1;
    }
}
