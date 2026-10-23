#include "types.h"

typedef struct {
    u32 flags;
    u32 mode;
    u8 vol;
    u8 p9;
    u16 fa;
    u8 fc;
} A;

extern void func_02009594(void *p, u32 v, u32 n);
extern s32 func_02086e90(A *a);

s32 func_02087fbc(u32 mode, u8 vol, u16 fa)
{
    A a;
    func_02009594(&a, 0, 0x10);
    a.flags = 1;
    a.mode = mode;
    a.vol = vol;
    a.fa = fa;
    a.fc = 1;
    return func_02086e90(&a);
}
