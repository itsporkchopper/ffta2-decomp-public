#include "types.h"
typedef struct { u8 pad[0x88]; s32 cnt; } P;
typedef struct { u32 pad[5]; P *f14; } G;
extern G data_02131644;
extern void func_020b1fdc(P *);
void func_020e0f6c(void)
{
    P *p = data_02131644.f14;
    if (p == 0) return;
    if (p->cnt > 0) {
        p->cnt--;
        return;
    }
    func_020b1fdc(p);
}
