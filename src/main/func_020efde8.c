#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
typedef struct {
    u8 p0[0x12];
    u8 b12;
    u8 p13[8];
    u8 b1b, b1c, b1d;
    u16 h1e, h20, h22;
} E;
extern void func_02009594(void *, u32, u32);
extern E *func_020cb3bc(u32);
extern u32 func_020b4e18(u32, u32);
extern u32 func_020b7f70(u32, u32);
extern u32 func_020b82c8(u32, u32);
extern u8 *func_020bbde8(u32, u32, u32, u32, s32 *, s32 *, u32);
u32 func_020efde8(u32 a, u32 b, u32 c, u8 *d)
{
    E *e;
    u8 *d10;
    u32 r11;
    u8 *row;
    u8 *r;
    u32 x10;
    u32 off;
    u32 t;
    u32 id;
    s32 i;
    u32 f;
    u32 cnt;
    s32 v34;
    s32 v30;
    u16 ids[3];
    u8 vals[3];
    cnt = 0;
    v34 = 0;
    v30 = 0;
    func_02009594(d, 0, c * 12);
    if (b < 1 || b > 0x19b) return 0;
    e = func_020cb3bc(b);
    ids[0] = e->h1e;
    ids[1] = e->h20;
    ids[2] = e->h22;
    vals[0] = e->b1b;
    vals[1] = e->b1c;
    vals[2] = e->b1d;
    d10 = d + 10;
    for (i = 0; i < 3; i++) {
        id = ids[i];
        if (id == 0 || d == 0) continue;
        f = 0;
        if (e->b12 >= 0x45 && e->b12 <= 0x51) {
            r = 0;
            v34 = 0;
            v30 = 0;
            f = 1;
        } else {
            if ((id >= 0x336 && id <= 0x352) || (id >= 0x353 && id <= 0x37a)) {
                x10 = vals[i];
                r11 = func_020b4e18(a, 6) & 0xff;
            } else {
                t = ids[i];
                r11 = func_020b7f70(t, vals[i]);
                x10 = func_020b82c8(t, r11);
            }
            r = func_020bbde8(a, id, x10, r11, &v34, &v30, 0);
        }
        off = cnt * 12;
        row = d + off;
        *(u16 *)(row + 4) = id;
        row[9] = vals[i];
        d10[off] = v34;
        *(u8 **)(d + off) = r;
        row[7] = f;
        if (r != 0) {
            row[0xb] = *r;
            row[8] = 1;
            row[6] = v30;
        } else if (a != 0) {
            d10[off] = 0;
        }
        cnt = (cnt + 1) & 0xff;
    }
    return cnt;
}
