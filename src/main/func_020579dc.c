#include "types.h"
typedef struct { u8 pad[0x26a8]; u32 *f; } A;
extern const u8 gNaXLShadowPath[];
extern u32 File_ReadAllocated(const void *a, u32 *b, u32 c, s32 d);
extern void func_02057988(u32 a, u32 *b);
extern void func_020579a0(A *o, u32 a, u32 b, u32 c);
extern void func_02057994(u32 a, u32 b, u32 c);
extern void Mem_Free(u32 a);
void func_020579dc(A *o, u32 b, u32 c, s32 d)
{
    u32 s4, s0;
    u32 r = File_ReadAllocated(gNaXLShadowPath, &s4, b, 1);
    if (d == 0) {
        func_02057988(r, &s0);
        func_020579a0(o, r, s0, c);
    }
    func_02057994(r, o->f[1], b);
    Mem_Free(r);
}
