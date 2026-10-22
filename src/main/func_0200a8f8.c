#include "types.h"
typedef struct { u16 a, b, c, d, e, f; } E;
typedef struct { u8 pad[2]; E e; } R;
u32 func_0200a8f8(u8 *d, u8 *out, u32 *st) {
    while (st[0] < *(u32 *)(d + 0x38)) {
        u32 w = *(u32 *)(d + 0x3c + st[0] * 4);
        s32 op = (u8)w;
        out[0] = w;
        w >>= 8;
        switch (op) {
        case 1: case 2: case 3: case 4: case 5: {
            u16 *s = (u16 *)(d + w);
            u16 *o = (u16 *)out;
            o[1] = s[0];
            o[2] = s[1];
            o[3] = s[2];
            o[4] = s[3];
            o[5] = s[4];
            st[0]++;
            return 1;
        }
        case 0x10: {
            u8 *p = d + w;
            while (st[1] < (u32)(p[1] - p[0] + 1)) {
                u16 *s = (u16 *)(p + st[1] * 12);
                u16 *o = (u16 *)out;
                o[0] = s[1];
                o[1] = s[2];
                o[2] = s[3];
                o[3] = s[4];
                o[4] = s[5];
                o[5] = s[6];
                st[1]++;
                return 1;
            }
            break;
        }
        case 0x11: {
            u8 *p = d + w;
            while (st[1] < 8) {
                if (p[st[1]] == 0) break;
                {
                    u16 *s = (u16 *)(p + st[1] * 12);
                    u16 *o = (u16 *)out;
                    o[0] = s[4];
                    o[1] = s[5];
                    o[2] = s[6];
                    o[3] = s[7];
                    o[4] = s[8];
                    o[5] = s[9];
                    st[1]++;
                    return 1;
                }
            }
            break;
        }
        default:
            break;
        }
        st[0]++;
        st[1] = 0;
    }
    return 0;
}
