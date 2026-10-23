#include "types.h"

typedef struct {
    u32 a;
    void *o;
    u32 c;
} S;

extern u32 func_020dc998(void *o, void *m);
extern void func_020b1cfc(s32 a, s32 b, void *f, void *p);

void func_020dca18(void *o)
{
    S s;

    s.o = o;
    func_020b1cfc(0, 0xb0, func_020dc998, &s);
}
