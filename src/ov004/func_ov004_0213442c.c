#include "types.h"

typedef struct { u32 a; u8 *p; } G;
extern G data_ov004_0213e0c8;

typedef struct { s8 v; u8 b; s8 c; s8 d; s16 e; s16 f; } E;
typedef struct { u8 pad[8]; } T;

extern void func_02102a44(s32 a, s32 b);
extern void func_02102a88(s32 a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_02102d24(void);

#pragma opt_strength_reduction off
void func_ov004_0213442c(void)
{
    s32 i;
    if (data_ov004_0213e0c8.p == 0) return;
    func_02102a44(0, -1);
    i = 0;
    goto cond;
body:
    {
        E *e = &((E *)(data_ov004_0213e0c8.p + 0x4c))[i];
        if (e->v != 0) {
            s16 idx = e->d != 0 ? e->f : e->e;
            func_02102a88(-1, *(T **)(data_ov004_0213e0c8.p + 0xc) + idx, 0x80, 0x60, e->b, 0, -1, 0);
            if (e->c < 0x18) e->c++;
            if (e->c >= 0x18) {
                e->c = 0;
                e->d ^= 1;
            }
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    func_02102d24();
}
#pragma opt_strength_reduction reset
