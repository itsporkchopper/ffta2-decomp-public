#include "types.h"

typedef struct { void *f0; u16 f4; u8 p6[0xe]; u16 f14; u8 p16[0x1e]; u16 f34; u16 f36; } S;

extern s32 func_ov013_02136230(s32 a, s32 b);
extern s32 func_ov013_02136d78(S *s);
extern void func_ov013_02136030(s32 a, s32 b);
extern void func_02007b60(void *p, u32 n);
extern s32 func_ov013_021360a0(s32 a, s32 b, S *c);

s32 func_ov013_02136c9c(s32 a, S *s)
{
    s32 r;

    r = func_ov013_02136230(1, 2);
    if (r != 0) {
        return r;
    }
    if (s == 0) {
        return 6;
    }
    if (s->f4 != 0 && s->f0 == 0) {
        return 6;
    }
    if (s->f34 + (s->f14 != 0 ? 0x2a : 0) > 0x200
        || s->f36 + (s->f14 != 0 ? 6 : 0) > 0x200) {
        return 6;
    }
    func_ov013_02136d78(s);
    func_ov013_02136030(7, a);
    func_02007b60(s, 0x40);
    if (s->f4 != 0) {
        func_02007b60(s->f0, s->f4);
    }
    r = func_ov013_021360a0(7, 1, s);
    if (r == 0) {
        r = 2;
    }
    return r;
}
