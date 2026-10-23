#include "types.h"
#pragma opt_propagation off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern int func_020e8b6c(void);

typedef struct {
    u16 a;
    u16 b;
    u8 c;
    u8 d;
    u16 pad;
    s32 e;
} E;

#pragma opt_strength_reduction off
void func_ov004_02139fd8(void)
{
    int i = 0;
    E *e = (E *)(data_ov004_0213e0c8.p + 0xa10);
    goto cond;
body:
    e[i].e = 0;
    e[i].a = 0;
    e[i].b = 0;
    e[i].c = 0;
    e[i].d = 0;
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
