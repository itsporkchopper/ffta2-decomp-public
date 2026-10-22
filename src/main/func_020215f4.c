#include "types.h"

#pragma opt_strength_reduction off
typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

extern s32 data_0211be7c;
extern u8 data_02127d04[];
extern u8 data_02127cfc[];
extern struct {
    E e[32];
    s32 n;
} data_02127d0c;

extern void func_02021458(void *);
extern void func_020276b8(u32);
extern void func_02021ffc(void);

void func_020215f4(void)
{
    s32 i;
    E *p;

    data_0211be7c = 1;
    func_02021458(data_02127d04);
    func_02021458(data_02127cfc);
    i = 0;
    goto cond;
body:
    p = &data_02127d0c.e[i];
    p->a = 0;
    p->b = 0;
    i++;
cond:
    if (i < 32) goto body;
    data_02127d0c.n = 0;
    func_020276b8(2);
    func_02021ffc();
}
