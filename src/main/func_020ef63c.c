#include "types.h"
typedef struct {
    u16 h0;
    u8 p2[4];
    u8 b6;
    u8 p7[0x1d];
    u8 b24_0 : 1;
    u8 b24_1 : 1;
    u8 b24_2 : 1;
    u8 b24_3 : 1;
    u8 b24_4 : 4;
    u8 b25_0 : 5;
    u8 b25_5 : 1;
    u8 b25_6 : 2;
} R;
extern void func_02009594(void *, u32, u32);
extern void func_020ef514(u32, u32, void *);
extern R *func_020cb3bc(u32);
extern u32 func_0208a674(void *, u32);
#pragma opt_lifetimes off
u32 func_020ef63c(u32 a0, u32 b0, u32 c, u32 d0, u16 *e0, u32 m0, s8 sidx)
{
    u32 m = m0;
    u32 d = d0;
    u16 *e = e0;
    R *r;
    u32 f = 1;
    s32 i;
    u32 a = a0;
    u32 b = b0;
    u16 list[5];
    u32 out[2];
    u8 cnt[7];
    s32 w;
    u32 x;
    u32 v;
    u32 save;
    func_02009594(cnt, 0, 7);
    i = 0;
    if (sidx >= 0) {
        goto c1;
b1:
        list[i] = e[i];
        if (m & (1 << i)) list[i] |= 0x8000;
        i++;
c1:
        if (i < 5) goto b1;
        m = 0;
        w = 0;
        i = 0;
        while (i != 5) {
            if (i == sidx) {
                save = list[i];
                i++;
                continue;
            }
            list[w++] = list[i];
            i++;
        }
        list[4] = save;
        i = 0;
        goto c3;
b3:
        if (list[i] & 0x8000) {
            list[i] &= ~0x8000;
            m |= 1 << i;
        }
        i++;
c3:
        if (i < 5) goto b3;
    } else {
        goto c2;
b2:
        list[i] = e[i];
        i++;
c2:
        if (i < 5) goto b2;
    }
    func_020ef514(a, b, out);
    for (i = 0; i < 5; i++) {
        v = list[i];
        if (v == 0) continue;
        if (m & (1 << i)) f |= 2; else f &= ~2;
        if (v < 1 || v > 0x19b) continue;
        r = func_020cb3bc(v);
        x = func_0208a674(out, r->h0);
        if (r->b25_5) x = c;
        if (x == 0) {
            switch (r->h0) {
            case 0x1a:
                if (d == 0x363) x = 1;
                break;
            case 0x1c:
                if (d == 0x373) x = 1;
                break;
            case 0x1b:
            case 0x1e:
                if (d == 0x374) x = 1;
                break;
            }
        }
        if (x == 0) return f | 4;
        switch (r->b6) {
        case 1: {
            u32 y = cnt[1];
            u32 q = y & 0x1f;
            u32 s = r->b24_0;
            u32 k;
            if (q > 2) return f | 0x100;
            k = 1;
            if (s) k = 2;
            if (d != 0x35c && r->h0 != 0x1a) {
                if (y & 0x40) return f | 0x1000;
            }
            if (d == 0x35a) {
                if (!r->b24_3) {
                    if (s) return f | 0x2000;
                }
                k = 1;
            }
            if (d == 0x35b) {
                if (!r->b24_2 && s == 0) return f | 0x4000;
                k = 2;
            }
            if (d == 0x35c) {
                if (q >= 1 && r->h0 != 0x1a && (y & 0x40)) {
                    if (!(y & 0x20) || !r->b24_1) return f | 0x8000;
                }
                if (r->b24_1) cnt[1] |= 0x20;
            }
            if (r->h0 != 0x1a) cnt[1] |= 0x40;
            else cnt[1] |= 0x80;
            cnt[1] += k;
            q = cnt[1] & 0x1f;
            if (q > 2) {
                if (q - k <= 1) f |= 0x200;
                return f | 0x100;
            }
            break;
        }
        case 2:
        case 3:
        case 4:
        case 5:
            if (cnt[r->b6] != 0) return f | 0x100;
            cnt[r->b6]++;
            break;
        case 6:
            cnt[6]++;
            break;
        default:
            break;
        }
    }
    return 0;
}
