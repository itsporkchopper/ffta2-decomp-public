#include "types.h"
typedef struct { u32 a; u32 b; u8 c; } T;
extern void func_020a4768(T *t);
extern void func_020a477c(T *t);
void func_020a4818(u32 a, u32 b, u8 c)
{
    T t;
    func_020a4768(&t);
    t.a = a;
    t.b = b;
    t.c = c;
    func_020a477c(&t);
}
