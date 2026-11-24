#include "types.h"
typedef struct { u16 h[5]; } H5;
typedef struct { u16 h[6]; } H6;
u32 SND_GetNextInstData(u8 *d, u8 *out, u32 *st) {
    u32 w;
    u32 raw;
    s32 op;
    while (st[0] < *(u32 *)(d + 0x38)) {
        raw = *(u32 *)(d + 0x3c + st[0] * 4);
        op = raw & 0xff;
        out[0] = raw;
        w = raw >> 8;
        switch (op) {
        case 1: case 2: case 3: case 4: case 5:
            *(H5 *)(out + 2) = *(H5 *)(d + w);
            st[0]++;
            return 1;
        case 0x10: {
            u8 *p = d + w;
            while (st[1] < (u32)(p[1] - p[0] + 1)) {
                *(H6 *)out = *(H6 *)(p + st[1] * 12 + 2);
                st[1]++;
                return 1;
            }
            break;
        }
        case 0x11: {
            u8 *p = d + w;
            while (st[1] < 8) {
                if (p[st[1]] == 0) break;
                *(H6 *)out = *(H6 *)(p + st[1] * 12 + 8);
                st[1]++;
                return 1;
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
