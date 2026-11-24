#include "types.h"

#define ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

void DGTi_hash2_arm4_small(u32 *h, u32 *src, s32 len)
{
    u32 w[32];
    u32 a, b, c, d, e;
    u32 t, f, m;
    s32 i;
    s32 left = len;
    a = h[0];
    b = h[1];
    c = h[2];
    d = h[3];
    e = h[4];
    do {
        u32 *p = w;
        for (i = 0; i < 16; i++) {
            u32 x = *src++;
            m = 0xff00ff;
            x = ((x & m) >> 8 | (x & m) << 24) | (m & ((x << 8) | (x >> 24)));
            p[16] = x;
            *p++ = x;
            t = 0x5a827999 + e + ROL(a, 5) + x + (((c ^ d) & b) ^ d);
            e = d; d = c; c = ROL(b, 30); b = a; a = t;
        }
        for (i = 0; i < 4; i++) {
            u32 x = ROL(p[0] ^ p[2] ^ p[8] ^ p[13], 1);
            p[16] = x;
            *p++ = x;
            t = x + e + 0x5a827999 + ROL(a, 5) + (((c ^ d) & b) ^ d);
            e = d; d = c; c = ROL(b, 30); b = a; a = t;
        }
        i = 0;
        tl3: if (i < 20) {
            u32 x = ROL(p[0] ^ p[2] ^ p[8] ^ p[13], 1);
            p[16] = x;
            *p++ = x;
            if (i == 12) p = w;
            t = x + e + 0x6ed9eba1 + ROL(a, 5) + (b ^ c ^ d);
            e = d; d = c; c = ROL(b, 30); b = a; a = t;
            i++;
            goto tl3;
        }
        a = h[0] += a;
        b = h[1] += b;
        c = h[2] += c;
        d = h[3] += d;
        e = h[4] += e;
        left -= 64;
    } while (left > 0);
}
