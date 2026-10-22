#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G data_0211e900;
extern s32 data_0211b984;
extern void func_02009164(s32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_02009430(u32 a, u32 b, u32 c);
void func_02005c80(u32 a, u32 b, u32 c)
{
    u32 d = data_0211e900.f10 + b - data_0211e900.fc;
    if (data_0211b984 != -1) {
        func_02009164(data_0211b984, a, d, c, 0, 0);
        return;
    }
    func_02009430(a, d, c);
}
