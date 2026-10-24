#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u8 pad[0x80]; s8 np[6]; s8 op[6]; u8 pad2[0x98 - 0x8c]; s32 v[6]; s32 t[6]; u8 pad3[0x9a0 - 0xc8]; u32 f9a0; } P;
typedef struct { u32 a; u32 b; P *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*cb)(int); } A;

extern int func_020e8b6c(void);
extern void func_ov004_0213a4c8(A *, int, int, int);
extern void func_ov004_0213aad0(int);


void func_ov004_0213abc8(A *arg)
{
    int i;
    int n;
    int st;
    int o;

    for (;;) {
        if (data_ov004_0213e0c8.p->f9a0 == 0) {
            i = 0;
            goto cond;
body:
            {
                P *p = data_ov004_0213e0c8.p;
                s8 *np = p->np;
                n = np[i];
                o = p->op[i];
                if (o != n) {
                    p->op[i] = n;
                    st = data_ov004_0213e0c8.p->op[i];
                    if (i == 0) {
                        if (st == 3) func_ov004_0213a4c8(arg, i, st, data_ov004_0213e0c8.p->v[i]);
                    } else if (st != 0) {
                        func_ov004_0213a4c8(arg, i, st, data_ov004_0213e0c8.p->v[i]);
                    }
                }
            }
            if (data_ov004_0213e0c8.p->t[i] != 0) {
                data_ov004_0213e0c8.p->t[i]--;
                if (data_ov004_0213e0c8.p->t[i] == 0) func_ov004_0213aad0(i);
            }
            i++;
cond:
            if (i < func_020e8b6c()) goto body;
        }
        arg->cb(1);
    }
}
