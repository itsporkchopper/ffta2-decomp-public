#include "types.h"

typedef struct E { u16 id; u8 m; u8 lo : 4; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; } E;

extern void func_02009594(void *p, u32 v, u32 n);
extern void func_ov007_02140594(u8 *p, u32 id);
extern s32 func_020f5e4c(u32 id);
extern u8 data_ov007_02142820[];
extern u8 data_ov007_02142822[];

void func_ov007_021407ac(u8 *p)
{
    s32 i, x, y, k;
    u8 *b0;
    u8 *b;
    E *e;
    s32 idx;
    s32 mn, mx, mnIdx, mxIdx;
    s32 nx, ny;

    b0 = p + 0x88;
    for (i = 0; i < 400; i++) {
        e = (E *)(b0 + i * 4);
        func_02009594(e, 0, 4);
        *(u16 *)(b0 + i * 4) = 0xffff;
        e->lo = 0xb;
    }
    mn = 0x200;
    mx = -1;
    for (i = 0; i < 0x200; i++) {
        func_ov007_02140594(p, (u16)i);
    }
    for (y = 0; y < 20; y++) {
        b = p + 0x88;
        for (x = 0; x < 20; x++) {
            idx = y * 20 + x;
            e = (E *)(b + idx * 4);
            if (*(u16 *)(b + idx * 4) == 0xffff) {
                continue;
            }
            if (e->b5 == 0) {
                for (k = 0; k < 8; k++) {
                    if (e->m & (1 << k)) {
                        nx = x + *(s16 *)(data_ov007_02142820 + k * 4);
                        ny = y + *(s16 *)(data_ov007_02142822 + k * 4);
                        if (nx < 0 || nx >= 20) {
                            e->m &= ~(1 << k);
                        } else if (ny < 0 || ny >= 20) {
                            e->m &= ~(1 << k);
                        } else if (((E *)(p + 0x88 + (ny * 20 + nx) * 4))->b5 == 0) {
                            e->m &= ~(1 << k);
                        }
                    }
                }
            }
            if (e->b4) {
                s32 v = func_020f5e4c(e->id);
                if (v < mn) {
                    mn = v;
                    mnIdx = idx;
                }
                if (v > mx) {
                    mx = v;
                    mxIdx = idx;
                }
            } else {
                e->id = 0xffff;
                e->lo = 0xb;
            }
        }
    }
    *(u16 *)(p + 0x6c8) = mnIdx;
    *(u16 *)(p + 0x6ca) = mxIdx;
}
