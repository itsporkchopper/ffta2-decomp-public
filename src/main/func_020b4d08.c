#include "types.h"

typedef struct S {
    void *f0;
    u32 f4;
    u8 f8;
    u8 f9;
    u8 fa;
} S;

extern void func_020b281c(void *p, s32 a, s32 b);

void func_020b4d08(S *s)
{
    if (s->f9 == 0) {
        return;
    }
    func_020b281c(s->f0, 0, 0);
    s->f8 = 0;
}
