#include "types.h"

typedef struct K {
    u16 f0, f2, f4, f6, f8;
    s8 fa; u8 fb; u8 fc; u8 fd; u16 fe; s16 f10; u32 f14;
} K;
extern K data_02125fe4;

void func_0201e8a8(void)
{
    K *k = &data_02125fe4;
    u16 keys = ((*(vu16 *)0x04000130 | *(vu16 *)0x027fffa8) ^ 0x2fff) & 0x2fff;
    u16 prev;
    u32 fl;
    if (k->fa > 0 || (k->f14 & 1)) {
        k->fb &= ~3;
        if (k->fa > 0) {
            k->fa--;
        }
        k->f0 = 0;
        k->f6 = 0;
        k->f4 = 0;
        k->f2 = 0;
        k->f8 = 0;
        k->f10 = 0;
        return;
    }
    if ((keys & 0x30) == 0x30) {
        keys &= ~0x10;
    }
    if ((keys & 0xc0) == 0xc0) {
        keys &= ~0x80;
    }
    prev = k->f0;
    k->f2 = keys & (keys ^ prev);
    k->f6 = ~keys & prev;
    k->f4 = k->f2;
    k->f0 = keys;
    if (keys != 0 && k->f8 == keys) {
        fl = k->fb;
        if ((fl & 3) == 0) {
            k->fb = fl | 1;
            k->f10 = k->fc;
        } else if (fl & 1) {
            if (k->f10 > 0) k->f10--;
            if (k->f10 == 0) {
                k->fb = (fl & ~1) | 2;
                k->f10 = k->fd;
                k->f4 = k->f4 | (keys & k->fe);
            }
        } else if (fl & 2) {
            if (k->f10 > 0) k->f10--;
            if (k->f10 == 0) {
                k->f4 = k->f4 | (keys & k->fe);
                k->f10 = k->fd;
            }
        }
    } else {
        k->f10 = 0;
        k->fb &= ~3;
    }
    k->f8 = keys;
}
