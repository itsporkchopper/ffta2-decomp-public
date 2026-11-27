#include "types.h"
extern s32 UiTexture_GetPaddedHeight(void *);
u32 UiTexture_GetHeightExponent(void *o) {
    if (o == 0) {
        return 0;
    }
    switch (UiTexture_GetPaddedHeight(o)) {
    case 0: return 0;
    case 8: return 0;
    case 0x10: return 1;
    case 0x20: return 2;
    case 0x40: return 3;
    case 0x80: return 4;
    case 0x100: return 5;
    case 0x200: return 6;
    case 0x400: return 7;
    default: return 0;
    }
}
