#include "types.h"
typedef struct { void *f0; s32 f4; } G;
extern G data_021316e0;
extern char data_0211e240[];
extern s32 func_0201fe38(char *name);
extern s32 func_0201fea0(s32 h);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void func_0201ffa4(s32 h, void *buf, s32 n);
extern void func_0201ffe8(s32 h);
void func_020e662c(void)
{
    s32 h;
    s32 n;
    data_021316e0.f4 = 0;
    data_021316e0.f0 = 0;
    h = func_0201fe38(data_0211e240);
    n = func_0201fea0(h);
    data_021316e0.f0 = Mem_AllocFromHeap(0, n, 6, 0);
    func_0201ffa4(h, data_021316e0.f0, n);
    func_0201ffe8(h);
}
