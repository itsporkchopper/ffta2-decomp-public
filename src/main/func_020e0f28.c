#include "types.h"
typedef struct { u8 pad[0x88]; s32 cnt; } P;
typedef struct { u32 pad[5]; P *f14; } G;
extern G data_02131644;
extern void func_020def9c(void);
extern void func_020b1cfc(u32, u32, void (*)(void), u32);
void func_020e0f28(void)
{
    P *p = data_02131644.f14;
    if (p != 0) {
        p->cnt++;
        return;
    }
    func_020b1cfc(0, 0xa4, func_020def9c, 0);
}
