#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    s8 st;
    u8 pad[3];
} E;

extern u8 data_02127f28[];
extern u32 func_02049dac(u32, u32);
extern u32 func_0204a004(void);
extern void func_0204a03c(u32, u32, u32, u32);

void func_020238c0(E *e)
{
    if (data_02127f28[0xe4] != 0) {
        e->st = 1;
        return;
    }
    e->f = func_02049dac(2, (u16)e->b);
    e->e = func_0204a004();
    func_0204a03c(2, (u16)e->b, e->f, e->e);
    e->st = 2;
    *(volatile u8 *)&data_02127f28[0xe4] = 1;
}
