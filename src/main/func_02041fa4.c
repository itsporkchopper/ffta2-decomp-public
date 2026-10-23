#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];
extern s32 _s32_div_f(s32, s32);
extern void func_0201b4f0(void *, s32);
extern void func_0201b284(void);

#pragma opt_strength_reduction off
void func_02041fa4(void)
{
    s32 i;
    i = 0;
    goto cond;
body:
    {
        S *s = &data_0212903c[i];
        if (s->f4) {
            if (s->ab0 > 0) {
                s32 t = s->ab0 - 1;
                s->ab0 = t;
                if (t <= 0) {
                    s->aa8 = s->ab8;
                } else {
                    s32 b = s->ab4;
                    s->aa8 = b + _s32_div_f((s->abc - t) * (s->ab8 - b), s->abc);
                }
            }
            if (s->aac != s->aa8) {
                s->aac = s->aa8;
                func_0201b4f0(s->h94, s->aa8 / 0x1000);
            }
        }
    }
    i++;
cond:
    if (i < 11) goto body;
    func_0201b284();
}
