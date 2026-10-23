#include "types.h"
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_02072ffc(s32 a, s32 k, s32 b, s32 c, u16 *p1, u16 *p0, u8 e, u8 f, s32 z, void *buf, s32 four);
extern s32 func_02072af0(void *buf, s32 n, s32 b, s32 c, u8 d, u8 e, u8 f, u8 g, u16 h, u16 *p);
extern s32 func_02072d30(u32 v);
s32 func_02072d60(s32 a, s32 b, s32 c, u8 d, u8 e8, u8 ec, u8 f0, u16 *p)
{
    u8 buf[0xb0];
    u16 pr[2];
    s32 r;
    func_02009594(buf, 0, 0xb0);
    r = func_02072ffc(a, 0x31f, b, c, &pr[1], &pr[0], ec, f0, 0, buf, 4);
    r = func_02072af0(buf, r, b, c, d, e8, ec, f0, 0x31f, p);
    if (func_02072d30(*p) == 0) r = 0;
    return r;
}
