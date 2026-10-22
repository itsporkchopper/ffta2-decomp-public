#include "types.h"

typedef struct {
    u8 pad[4];
    u8 *f4;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32 v);
extern void func_02007b44(void *p, u32 n);
extern G data_ov013_0213f5c0;

u16 func_ov013_021366ec(void)
{
    u16 r;
    u32 s = func_02008b2c();
    if (data_ov013_0213f5c0.p == 0) {
        r = 0;
    } else {
        u8 *q = data_ov013_0213f5c0.p->f4;
        func_02007b44(q + 0x86, 2);
        r = *(u16 *)(q + 0x86);
    }
    func_02008b40(s);
    return r;
}
