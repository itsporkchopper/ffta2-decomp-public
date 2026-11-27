#include "types.h"
u32 UiTexture_GetPaletteBankByteSize(u8 *o) {
    if (o == 0) {
        return 0;
    }
    switch (o[6]) {
    case 2: return 8;
    case 3: return 0x20;
    case 4: return 0x200;
    case 1: return 0x40;
    case 6: return 0x10;
    default: return 0;
    }
}
