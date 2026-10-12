#include "types.h"

extern u8 *data_ov005_02138dc0;
extern u8 *func_020e89a0(void);
extern s32 func_ov005_021335f8(void);
extern s32 func_020e8ab8(s32);
extern s32 func_020e88e8(s32);
extern void func_ov005_02134864(void *, s32, s32);

void func_ov005_021349b4(s32 flag)
{
    void *buf;
    s32 i;
    s32 n;
    u8 *q;
    s32 w;
    u8 *g;
    g = data_ov005_02138dc0;
    n = 0;
    q = func_020e89a0();
    buf = *(void **)(g + 0xcc);
    w = func_ov005_021335f8();
    i = n;
    for (; i < 5; i++) {
        u8 *r = q + *(s32 *)(data_ov005_02138dc0 + 0x3e8) * 5;
        s32 c = *(s8 *)(r + 0x74 + i);
        if (c != 0) {
            s32 pal = 8;
            s32 x = func_020e8ab8(c);
            if (w == 0 || x != 0 || flag != 0) {
                if (func_020e88e8(c) == 0x20) pal = 9;
            }
            func_ov005_02134864(buf, n, pal);
            n++;
        }
    }
}
