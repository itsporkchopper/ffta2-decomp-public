#include "types.h"
typedef struct { void (*f)(u32); u32 b; u8 c; u8 pad[3]; } E;
extern E data_02120860[];
void func_0200a5a8(u32 v) {
    E *e = &data_02120860[(u8)v];
    if ((u8)((s32)v >> 8) != e->c) return;
    if (e->f == 0) return;
    e->f(e->b);
}
