#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D data_02131420;
extern void func_0200dbfc(void);
extern s32 func_0200dc90(void *);
extern void func_0200decc(void *, void *);

void func_020ca554(void)
{
    D *d = &data_02131420;
    u16 s[4];
    if (d->b10 == 0) return;
    d->h14 = 0;
    do {
        func_0200dbfc();
    } while (func_0200dc90(s) != 0);
    func_0200decc(d, s);
    if (s[2] == 1 && s[3] == 0) {
        if (d->h0 > 0x100 || d->h2 > 0xc0) return;
        if (d->b13 != 0) return;
        d->h14 = (d->h14 | 1) & ~8;
        if (d->b11 == 0) {
            d->h14 |= 0xc;
            d->h8 = d->h0;
            d->ha = d->h2;
            d->hc = d->h0;
            d->he = d->h2;
            d->b11 = 1;
            d->h16 = 0x10;
            return;
        }
        d->hc = d->h0;
        if (d->h16 > 0) d->h16--;
        d->he = d->h2;
        d->b11 = 2;
        if (d->h16 != 0) return;
        d->h16 = 4;
        d->h14 |= 8;
        return;
    }
    if (d->b11 != 0 && d->b13 == 0) {
        d->h14 = 2;
        if (d->b12 != 0) {
            d->b12 = 0;
            d->h14 &= ~2;
        }
    }
    d->b13 = 0;
    d->h16 = 0;
    d->b11 = 0;
    d->h0 = 0;
    d->h2 = 0;
    d->h4 = 0;
    d->h6 = 0;
}
