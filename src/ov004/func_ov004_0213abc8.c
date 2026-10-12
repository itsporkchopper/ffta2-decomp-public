#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*cb)(int); } A;

extern int func_020e8b6c(void);
extern void func_ov004_0213a4c8(A *, int, int, int);
extern void func_ov004_0213aad0(int);

#pragma opt_strength_reduction off
void func_ov004_0213abc8(A *arg)
{
    int i;
    int off;
    s8 *np;
    s8 *op;
    int n;
    int o;
    int st;

    for (;;) {
        if (*(u32 *)(data_ov004_0213e0c8.p + 0x9a0) == 0) {
            i = 0;
            goto cond;
body:
            {
                np = (s8 *)(data_ov004_0213e0c8.p + 0x80);
                op = (s8 *)(data_ov004_0213e0c8.p + 0x86);
                n = np[i];
                o = op[i];
                if (o != n) {
                    op[i] = n;
                    st = *(s8 *)(data_ov004_0213e0c8.p + i + 0x86);
                    if (i == 0) {
                        if (st == 3) func_ov004_0213a4c8(arg, i, st, *(s32 *)(data_ov004_0213e0c8.p + i * 4 + 0x98));
                    } else if (st != 0) {
                        func_ov004_0213a4c8(arg, i, st, *(s32 *)(data_ov004_0213e0c8.p + i * 4 + 0x98));
                    }
                }
            }
            off = i << 2;
            if (((s32 *)data_ov004_0213e0c8.p)[i + 44] != 0) {
                s32 *c = (s32 *)(data_ov004_0213e0c8.p + 0xb0);
                c[i]--;
                if (*(s32 *)(data_ov004_0213e0c8.p + off + 0xb0) == 0) func_ov004_0213aad0(i);
            }
            i++;
cond:
            if (i < func_020e8b6c()) goto body;
        }
        arg->cb(1);
    }
}
