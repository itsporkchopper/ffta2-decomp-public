#include "types.h"
extern u32 data_0211cf30;
extern struct { u32 pad[2]; u32 f8; } data_0212f048;
u32 GraphicsHeap_GetAndAdvanceGlyphUploadCursor(u32 n) {
    u32 cur = data_0211cf30;
    u32 nx = cur + n;
    if (nx <= data_0212f048.f8) {
        data_0211cf30 = nx;
        return cur;
    }
    return cur;
}
