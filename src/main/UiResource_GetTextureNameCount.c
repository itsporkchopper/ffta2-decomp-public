#include "types.h"
typedef struct { u8 pad[4]; u16 n; } O;
u32 UiResource_GetTextureNameCount(u8 *resourceData) {
    u32 idx;
    u32 off;
    idx = ((O *)resourceData)->n << 2;
    idx += 6;
    off = *(u16 *)(resourceData + idx);
    if (off == 0) {
        return 0;
    }
    return resourceData[off];
}
