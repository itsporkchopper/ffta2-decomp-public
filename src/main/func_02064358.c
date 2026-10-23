#include "types.h"
typedef struct { u8 pad[0x12]; u16 h12; } T;
extern T *func_02063ddc(u32);
extern u32 func_020415a0(u32, T *);
T *func_02064358(u32 a, u8 *o)
{
    T *t = func_02063ddc(a);
    t->h12 = 1;
    *(u32 *)(o + 0xc4) = func_020415a0(*(u32 *)(o + 0xc4), t);
    return t;
}
