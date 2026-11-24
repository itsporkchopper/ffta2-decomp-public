#include "types.h"
typedef struct { u8 pad[0x26a4]; u32 *f; } A;
extern const u8 data_0211c484[];
extern u32 File_ReadAllocated(const void *a, u32 *b, u32 c, s32 d);
extern void func_02057a5c(u32 a, u32 *b);
extern void func_02057ad8(A *o, u32 a, u32 b, u32 c);
extern void func_02057a78(u32 a, u32 b, u32 c);
extern void Mem_Free(u32 a);
void func_02057b14(A *o, u32 b, u32 c, s32 d)
{
    u32 s4, s0;
    u32 r = File_ReadAllocated(data_0211c484, &s4, b, 1);
    if (d == 0) {
        func_02057a5c(r, &s0);
        func_02057ad8(o, r, s0, c);
    }
    func_02057a78(r, o->f[1], b);
    Mem_Free(r);
}
