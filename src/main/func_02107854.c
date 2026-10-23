#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; u16 fc; u16 fe; } T;

extern void func_02009594(void *, u32, u32);
extern void func_020e6338(u32, void *);

void func_02107854(u16 a, u16 b)
{
    T t;
    func_02009594(&t, 0, 0x10);
    t.f0 = 0;
    t.f4 = 0;
    t.f8 = 3;
    t.fc = a;
    t.fe = b;
    func_020e6338(0, &t);
}
