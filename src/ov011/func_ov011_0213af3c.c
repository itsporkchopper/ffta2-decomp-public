#include "types.h"
typedef struct { u32 w0; u32 w4; u32 id : 16; u32 hi : 16; } It;
extern u8 *func_020cb02c(u32);
s32 func_ov011_0213af3c(It *a, It *b) {
    u8 *ra = func_020cb02c(a->id);
    u8 *rb = func_020cb02c(b->id);
    s32 d = ra[10] - rb[10];
    if (d != 0) { return d; }
    return a->id - b->id;
}
