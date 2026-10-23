#include "types.h"

extern void *func_020b98a0(u32 n);
extern void func_020b9360(void *u, u32 a);
extern void func_020b96c0(void *u, u32 a);
extern void func_020f154c(void *u, u32 a);
extern void func_020ba740(void *u);

void *func_020ba924(u32 a)
{
    void *u;

    u = func_020b98a0(0);
    if (u == 0) return 0;
    func_020b9360(u, a);
    func_020b96c0(u, 0);
    func_020f154c(u, 1);
    func_020ba740(u);
    return u;
}
