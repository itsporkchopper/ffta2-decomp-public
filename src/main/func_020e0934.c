#include "types.h"
typedef struct { u8 pad[0x7c]; u8 st; } P;
typedef struct { u32 pad[6]; P *f18; P *f1c; P *f20; } G;
extern G data_02131644;
u32 func_020e0934(void)
{
    P *p = data_02131644.f18;
    if (p != 0) return p->st;
    return 0;
}
