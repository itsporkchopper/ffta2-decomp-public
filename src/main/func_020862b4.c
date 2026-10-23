#include "types.h"

typedef struct { u8 pad[8]; u32 f8; u32 fc; } R;

extern void func_02086244(void *, void *);
extern R *func_020861a0(void *, u32, u32);
extern void func_02085864(void *, void *);

void func_020862b4(u8 *o, void *pool, u32 idx)
{
    R *r;
    func_02086244(o + 8, pool);
    func_02086244(o + 0xc, pool);
    r = func_020861a0(pool, idx, 0x14);
    r->f8 = *(u32 *)o;
    r->fc = *(u32 *)(o + 4);
    func_02085864(r, o + 8);
}
