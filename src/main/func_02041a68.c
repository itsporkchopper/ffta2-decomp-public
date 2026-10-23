#include "types.h"

typedef struct {
    u32 pad[4];
    u8 f10;
    u8 pad1[3];
    u8 *f14;
    u32 f18;
    u32 f1c;
    s32 f20;
} S;

extern void func_020419f0(u8 *e);
extern void func_02030454(u8 *p);
extern void func_0208610c(u32 p);
extern void func_020a18a4(s32 a, s32 *b);

#pragma opt_strength_reduction off
void func_02041a68(S *s)
{
    if (s->f14 != 0) {
        s32 i = 0;
        goto cond;
    body:
        func_020419f0(s->f14 + i * 8);
        i++;
    cond:
        if (i < s->f10) goto body;
        func_02030454(s->f14);
        s->f14 = 0;
    }
    s->f10 = 0;
    if (s->f1c != 0) {
        func_0208610c(s->f1c);
        s->f1c = 0;
    }
    s->f18 = 0;
    if (s->f20 != -1) {
        func_020a18a4(4, &s->f20);
    }
}
