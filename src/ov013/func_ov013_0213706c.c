#include "types.h"

typedef struct { u8 p0[0x4]; u8 *f4; } S;

extern S *func_ov013_021361bc(void);
extern s32 func_ov013_02136230(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void DC_InvalidateRange(void *p, u32 n);
extern void func_ov013_02136030(s32 a, s32 b);
extern s32 func_ov013_021360a0(s32 a, s32 b, s32 c);

s32 func_ov013_0213706c(s32 a, u32 b)
{
    S *s;
    s32 r;
    u16 t;

    s = func_ov013_021361bc();
    r = func_ov013_02136230(5, 7, 9, 8, 10, 11);
    if (r != 0) {
        return r;
    }
    t = *(u16 *)s->f4;
    if (t == 7 || t == 9) {
        if (b < 1 || b > 15) {
            return 6;
        }
        DC_InvalidateRange(s->f4 + 0x182, 2);
        if (!(*(u16 *)(s->f4 + 0x182) & (1 << b))) {
            return 7;
        }
    } else if (b != 0) {
        return 6;
    }
    func_ov013_02136030(0xd, a);
    r = func_ov013_021360a0(0xd, 1, 1 << b);
    if (r == 0) {
        r = 2;
    }
    return r;
}
