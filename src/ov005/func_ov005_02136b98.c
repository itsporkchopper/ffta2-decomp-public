#include "types.h"

typedef struct E { s8 a; u8 b; s16 c; s16 d; s16 e; s16 f; } E;
typedef struct G {
    u8 pad0[0x16c];
    u8 *tbl;
    u8 pad1[0x1ac - 0x170];
    s32 cnt;
    E ents[0x30];
} G;
extern G *data_ov005_02138dc0;
extern void func_02102a44(s32, s32);
extern void func_02102a88(s32, void *, s32, s32, s32, s32, s32, s32);
extern void func_02102d24(void);

#pragma opt_strength_reduction off
void func_ov005_02136b98(void)
{
    s32 i;
    func_02102a44(0, -1);
    if (data_ov005_02138dc0->cnt != 0) {
        i = 0;
        goto c;
    b:
        {
            G *g = data_ov005_02138dc0;
            E *e = &g->ents[i];
            if (e->a != 0) {
                func_02102a88(-1, g->tbl + e->e * 8, e->c, e->d, e->b, 0, -1, 0);
            }
            i++;
        }
    c:
        if (i < 0x30) goto b;
    }
    func_02102d24();
}
#pragma opt_strength_reduction reset
