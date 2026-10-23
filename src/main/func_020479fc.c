#include "types.h"
typedef struct { u16 h; u8 b2; u8 pad[5]; } S8;
extern void func_020478e4(s32 d, s32 b, s32 idx, void *p);
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_020b4e18(s32 a, s32 b);
void func_020479fc(s32 d, s32 b)
{
    S8 s;
    if (d == 0) {
        func_020478e4(d, b, 0, 0);
        return;
    }
    func_02009594(&s, 0, 8);
    s.b2 = 2;
    s.h = func_020b4e18(d, 9);
    func_020478e4(d, b, 0, &s);
}
