#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*cb)(int); } A;
typedef struct {
    u16 a;
    u16 b;
    u8 c;
    u8 d;
    u16 pad;
    s32 e;
} E;

extern int func_020e8b6c(void);
extern void func_ov004_021338ec(s32, int, int, int, int);

#pragma opt_strength_reduction off
void func_ov004_0213a2c4(A *arg)
{
    int i;

    for (;;) {
        i = 0;
        goto cond;
body:
        {
            E *e = (E *)(data_ov004_0213e0c8.p + 0xa10) + i;
            if (e->e != 0 && e->b != e->a) {
                e->a = e->b;
                func_ov004_021338ec(e->e, e->a, 2, 0, 1);
            }
        }
        i++;
cond:
        if (i < func_020e8b6c()) goto body;
        arg->cb(1);
    }
}
