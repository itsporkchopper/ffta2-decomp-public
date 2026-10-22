#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G data_0211e91c;
extern s32 data_0211b984;
extern void func_02008f44(s32 h, u32 a, u32 b, u32 c);
extern void func_02009164(s32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_02009430(u32 a, u32 b, u32 c);
void func_02006004(u32 a, u32 b, u32 c)
{
    u32 r4 = data_0211e91c.f18;
    u32 d;
    if (r4 == 0) {
        d = data_0211e91c.f4 + b;
    } else {
        u32 lim = data_0211e91c.f1c;
        if (b + c < lim) {
            d = data_0211e91c.f4 + b;
        } else if (b >= lim) {
            d = r4 + b - lim;
        } else {
            u32 n = lim - b;
            u32 base = data_0211e91c.f4;
            if (data_0211b984 != -1 && n > 0x30) {
                func_02008f44(data_0211b984, a, base + b, n);
            } else {
                func_02009430(a, base + b, n);
            }
            if (data_0211b984 != -1) {
                func_02009164(data_0211b984, a + n, r4, c - n, 0, 0);
                return;
            }
            func_02009430(a + n, r4, c - n);
            return;
        }
    }
    if (data_0211b984 != -1) {
        func_02009164(data_0211b984, a, d, c, 0, 0);
        return;
    }
    func_02009430(a, d, c);
}
