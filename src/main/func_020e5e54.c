#include "types.h"

extern void func_020e5efc(u8 *o, u32 v);
extern void func_020538bc(s32 h);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_020850f8(u32 a, void *b, void *c);
extern void func_02053884(s32 h, void *p);

void func_020e5e54(u8 *o, u16 v)
{
    u8 buf[0x510];
    if (o == 0) return;
    if (o[0x80] != 0x80) return;
    if (*(s32 *)(o + 0xf4) == -1) {
        o[0xd0] = 0;
        func_020e5efc(o, v);
        return;
    }
    if (o[0xd0] != 1) return;
    func_020538bc(*(s32 *)(o + 0xf4));
    func_02009594(buf, 0, 0x510);
    buf[0] = 1;
    *(u16 *)(o + 0xd2) = v;
    func_020850f8(*(u16 *)(o + 0xd2), buf + 4, buf + 0x404);
    func_02053884(*(s32 *)(o + 0xf4), buf);
}
