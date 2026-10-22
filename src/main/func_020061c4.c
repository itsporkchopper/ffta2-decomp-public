#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G data_0211e91c;
extern s32 data_0211b984;
extern void func_02009164(s32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_02009430(u32 a, u32 b, u32 c);
void func_020061c4(u32 a, u32 b, u32 c)
{
    u32 base = data_0211e91c.f8;
    if (data_0211b984 != -1) {
        func_02009164(data_0211b984, a, base + b, c, 0, 0);
        return;
    }
    func_02009430(a, base + b, c);
}
