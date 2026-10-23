#include "types.h"

typedef struct {
    u8 a;
    s32 b;
} A;

typedef struct {
    s32 f0;
    A *f4;
    s32 f8;
} B;

extern void func_02104da0(void);
extern void func_020b1cfc(s32, s32, void *, void *);

void func_02105064(u8 a, s32 b)
{
    B y;
    A x;
    x.a = a;
    x.b = b;
    y.f4 = &x;
    func_020b1cfc(0, 0x90, func_02104da0, &y);
}
