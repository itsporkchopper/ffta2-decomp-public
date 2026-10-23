#pragma opt_propagation off
#include "types.h"

typedef struct {
    s8 sign;
    s8 unused;
    s16 exp;
    struct {
        u8 length;
        u8 text[32];
    } sig;
} decimal;

extern s32 func_02017a54(double);
extern s32 func_02017a68(double);
extern double func_02016cf4(double, s32 *);
extern double func_02016db0(double, s32);
extern u32 func_020179c0(u64);
extern u64 func_02017f6c(double);
extern void func_02017414(decimal *, s32);
extern void func_02017128(decimal *, u64);
extern void func_020171f4(decimal *, const decimal *, const decimal *);

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(u32 *)&(x))

void func_02017798(decimal *d, double x)
{
    s8 sign;
    double frac;
    u64 m;
    s32 n;
    decimal int_d;
    decimal pow_d;
    s32 exp;
    double t;

    sign = (func_02017a54(x) != 0);
    if (0.0 == x) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = 0;
        return;
    }
    if (func_02017a68(x) <= 2) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = (func_02017a68(x) == 1) ? 'N' : 'I';
        return;
    }
    if (sign) {
        x = -x;
    }
    frac = func_02016cf4(x, &exp);
    t = frac;
    m = ((u64)(HI(t) | 0x100000) << 32) | LO(t);
    { u64 q = m & -m; s32 z = 0; q += (s64)(z - 1); n = 53 - func_020179c0(q); }
    func_02017414(&pow_d, exp - n);
    func_02017128(&int_d, func_02017f6c(func_02016db0(frac, n)));
    func_020171f4(d, &int_d, &pow_d);
    d->sign = sign;
}
