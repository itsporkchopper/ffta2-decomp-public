#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 a;
    u32 b;
    u32 c;
    u32 w18;
    u32 w1c;
    u8 d;
    u8 e;
    u8 pad22[2];
    u32 f;
    u32 pad28[2];
} Req;

extern void MI_CpuFill8(void *, u32, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern u32 EfxPool_CreateInstance(Req *);

u32 EfxPool_CreateInstanceFromArguments(u32 a, u32 b, u32 c, u8 d, u8 e, u32 f)
{
    Req r;
    u32 res;

    MI_CpuFill8(&r, 0, 0x30);
    r.a = a;
    r.b = b;
    r.c = c;
    r.d = d;
    r.e = e;
    r.f = f;
    Mem_SetAllocMode(5);
    res = EfxPool_CreateInstance(&r);
    Mem_ResetAllocMode();
    return res;
}
