#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, f24, f28, f2c; } data_0212f27c;
extern u32 data_0212f29c[];
extern char data_0211d0a4[], data_0211d0b0[], data_0211d0c0[], data_0211d0cc[];
extern u32 func_020a28c8(void *, u32, u32);
void func_020a2918(u32 m) {
    void *s = 0;
    u32 k = 0;
    if (m & 1) {
        if (data_0212f27c.f20 == 0) {
            data_0212f27c.f20 = func_020a28c8(data_0211d0a4, 0, 0);
        }
        m &= ~1;
    }
    if (m & 6) {
        if (data_0212f27c.f24 != 0 || data_0212f27c.f28 != 0) {
            m &= ~6;
        }
    }
    if (m & 0xe) {
        if (data_0212f27c.f2c != 0) {
            m &= ~8;
        }
    }
    if (m & 2) {
        s = data_0211d0b0;
        k = 1;
    } else if (m & 4) {
        s = data_0211d0c0;
        k = 2;
    } else if (m & 8) {
        s = data_0211d0cc;
        k = 3;
    }
    if (k == 0) {
        return;
    }
    if (data_0212f29c[k] != 0) {
        return;
    }
    data_0212f29c[k] = func_020a28c8(s, 1, k);
}
