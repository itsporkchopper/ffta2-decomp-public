#include "types.h"
typedef struct { s32 x, y, z; } V3;
extern V3 data_ov000_01fffd54;
extern V3 data_ov000_01fffd60;
extern s16 data_02114774[];
extern BOOL func_0208f048(void);
extern void func_0208fac0(s16 *a, s16 *b);
extern void func_020052a0(V3 *a, V3 *b, V3 *c, u32 d, u32 e);
void func_ov000_01ffd06c(s32 a, s32 b, s32 ang, u32 e)
{
    V3 p = data_ov000_01fffd54;
    V3 z = {0, 0, 0};
    V3 q = data_ov000_01fffd60;
    s16 sx, sy;
    if (func_0208f048()) {
        s32 x, y;
        func_0208fac0(&sx, &sy);
        x = sx + 0x80 - a;
        y = sy + 0x60 - b;
        p.x = x;
        p.y = y;
        z.x = x;
        z.y = y;
    }
    q.x = data_02114774[(((u16)ang) >> 4) * 2];
    q.y = -data_02114774[(((u16)ang) >> 4) * 2 + 1];
    func_020052a0(&p, &q, &z, 1, e);
}
