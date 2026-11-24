#include "types.h"
#pragma opt_propagation off
typedef struct { u8 pad[4]; u16 n; } O;
u8 *UiResource_GetTextureNameEntry(u8 *resourceData, s32 k) {
    u32 off;
    u32 idx;
    u8 i;
    u32 n;
    if (k == 0xf) {
        return 0;
    }
    idx = ((O *)resourceData)->n << 2;
    idx += 6;
    off = *(u16 *)(resourceData + idx);
    if (off == 0) {
        return 0;
    }
    resourceData = resourceData + off + 1;
    i = 0;
    goto cond;
body:
    n = resourceData[0];
    i = i + 1;
    resourceData += n + 1;
cond:
    if (i < k) goto body;
    return resourceData;
}
