#include "types.h"
typedef struct { u8 pad[0x7c]; u8 st; } P;
typedef struct { u32 pad[6]; P *f18; P *f1c; P *f20; } G;
extern G data_02131644;
extern void UiObj_HideTree(P *);
void func_020e06b0(void)
{
    P *p = data_02131644.f20;
    u32 s;
    if (p == 0) return;
    s = p->st;
    if (s != 0) { if (s != 5) { if (s != 6) goto go; } } return; go:;
    UiObj_HideTree(p);
}
