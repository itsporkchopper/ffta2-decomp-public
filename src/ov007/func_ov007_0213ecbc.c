#include "types.h"

typedef struct F8 { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } F8;
extern F8 *func_020b1888(u8 *p, u32 n);

void func_ov007_0213ecbc(u8 *p, u32 v)
{
    F8 *r;
    if (p == 0) {
        return;
    }
    r = func_020b1888(p + 0x24, 0);
    r->f = v;
}
