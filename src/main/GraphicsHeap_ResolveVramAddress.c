#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gHeaps[];
extern u32 Scene_GetCurrentId(void);
u32 GraphicsHeap_ResolveVramAddress(s32 i, u32 off) {
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    switch (i) {
    case 8:
    case 11:
        return off + 0x6820000;
    case 2:
        return off + 0x6800000;
    case 10:
        return off + gHeaps[i].a + 0x6600000;
    case 0: case 1:
    case 3: case 4: case 5: case 6: case 7: case 9:
    default:
        return 0;
    }
}
