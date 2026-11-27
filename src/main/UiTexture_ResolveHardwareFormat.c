#include "types.h"
u32 UiTexture_ResolveHardwareFormat(u8 *o) {
    switch (o[6]) {
    case 0: return 2;
    case 1: return 3;
    case 2: return 4;
    case 4: return 1;
    case 5: return 6;
    default: return 0;
    }
}
