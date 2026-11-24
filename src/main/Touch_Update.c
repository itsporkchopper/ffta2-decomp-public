#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D gTouch;
extern void TP_RequestSamplingAsync(void);
extern s32 TP_WaitRawResult(void *);
extern void TP_GetCalibratedPoint(void *, void *);

void Touch_Update(void)
{
    D *d = &gTouch;
    u16 s[4];
    if (d->b10 == 0) return;
    d->h14 = 0;
    do {
        TP_RequestSamplingAsync();
    } while (TP_WaitRawResult(s) != 0);
    TP_GetCalibratedPoint(d, s);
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
        d->he = d->h2;
        if (d->h16 > 0) d->h16--;
        d->b11 = 2;
        if (d->h16 != 0) return;
        d->h14 |= 8;
        d->h16 = 4;
        return;
    }
    if (d->b11 != 0 && d->b13 == 0) {
        d->h14 = 2;
        if (d->b12 != 0) {
            d->h14 &= ~2;
            d->b12 = 0;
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
