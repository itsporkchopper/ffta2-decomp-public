#include "types.h"

typedef struct {
    u32 pad[4];
    u16 f10;
    u8 f12;
    u32 f14;
    u32 f18;
    s32 f1c;
    u32 f20;
} S;

extern void func_02030454(u32 p);
extern void func_020a18a4(s32 a, s32 *b);

void func_02040c18(S *s)
{
    s->f10 = 0;
    s->f12 = 0;
    s->f14 = 0;
    if (s->f18 != 0) {
        func_02030454(s->f18);
        s->f18 = 0;
    }
    if (s->f20 != 0) {
        func_02030454(s->f20);
        s->f20 = 0;
    }
    if (s->f1c != -1) {
        func_020a18a4(5, &s->f1c);
        s->f1c = -1;
    }
}
