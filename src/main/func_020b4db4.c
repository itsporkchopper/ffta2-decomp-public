#include "types.h"

typedef struct S {
    void *f0;
    void (*f4)(struct S *);
    u8 f8;
    u8 f9;
    u8 fa;
} S;

extern void func_020b4d08(S *s);
extern S *UiTexture_GetOrLoad(S *s, s32 a, s32 b, s32 c);

S *func_020b4db4(S *s, s32 a, s32 b)
{
    if (s == 0) {
        return 0;
    }
    s->f4 = func_020b4d08;
    s->fa++;
    return UiTexture_GetOrLoad(s, a, b, 0);
}
