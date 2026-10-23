#include "types.h"
typedef struct { u8 pad[0x7c]; u8 st; u8 pad2; u8 idx; u8 p3; void *h[1]; } P;
typedef struct { u32 pad[6]; P *f18; P *f1c; P *f20; } G;
extern G data_02131644;
extern void func_020de37c(void *);
void func_020e0834(void)
{
    P *p = data_02131644.f1c;
    if (p == 0 || p->idx == 0xff) return;
    func_020de37c(p->h[p->idx]);
    p->idx = 0xff;
}
