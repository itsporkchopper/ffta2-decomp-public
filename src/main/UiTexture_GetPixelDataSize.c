#include "types.h"
s32 UiTexture_GetPixelDataSize(u8 *o) {
    s32 r;
    if (o == 0) {
        return 0;
    }
    r = *(u16 *)(o + 2) * *(u16 *)(o + 4);
    switch (o[6]) {
    case 2: return r >> 2;
    case 3: return r >> 1;
    }
    return r;
}
