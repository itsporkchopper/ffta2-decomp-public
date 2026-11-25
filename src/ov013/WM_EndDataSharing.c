#include "types.h"

typedef struct {
    u8 p0[0x80e];
    u16 fe;
    u8 p810[6];
    u16 f16;
    u8 p18[4];
    u16 f1c;
} B;

extern void func_ov013_02136778(u32 a, s32 b, s32 c);

s32 func_ov013_0213772c(B *p)
{
    if (p == 0) {
        return 6;
    }
    if (p->fe == 0) {
        return 3;
    }
    func_ov013_02136778(p->f16, 0, 0);
    p->fe = 0;
    p->f1c = 0;
    return 0;
}
