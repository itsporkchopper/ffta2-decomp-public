#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 p[0x12]; u8 f12; u8 q[5]; } E;
extern void func_020cab94(void);
extern void func_020d0c78(s32 a, s32 b);
extern void func_020cad6c(s32 a, s32 b);
extern s32 func_020cae38(void);
extern void func_020cae98(s32 a);
extern void func_0201e21c(s32 a);
extern E *func_020cb20c(s32 a);
extern void func_020d0c20(u32 a, s32 b);
void func_020cabcc(void)
{
    E *e;
    s32 i;
    func_020cab94();
    func_020d0c78(0x14, 1);
    func_020cad6c(9, -1);
w:
    if (func_020cae38() == 0) {
        func_0201e21c(1);
        goto w;
    }
    e = func_020cb20c(0);
    i = 0;
    goto cond;
body:
    func_020d0c20((u16)(i + 0x6a), e[i].f12 == 0 ? 1 : 0);
    i++;
cond:
    if (i < 0x8a) goto body;
    func_020cae98(9);
}
