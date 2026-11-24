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
extern s32 __fpclassifyd(double);
extern double func_02016cf4(double, s32 *);
extern double func_02016db0(double, s32);
extern u32 func_020179c0(u64);
extern u64 _ll_ufrom_d(double);
extern void func_02017414(decimal *, s32);
extern void func_02017128(decimal *, u64);
extern void MslDecimal_MultiplySignificands(decimal *, const decimal *, const decimal *);


static inline s32 ctz64(u64 x) { return func_020179c0((x & -x) - 1); }
static inline s32 ctz(double x) { return ctz64(0x0010000000000000ULL | *(u64 *)&x); }
void func_02017798(decimal *d, double x)
{
    s8 sign;
    double frac;
    s32 n;
    decimal int_d;
    decimal pow_d;
    s32 exp;

    sign = (func_02017a54(x) != 0);
    if (0.0 == x) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = 0;
        return;
    }
    if (__fpclassifyd(x) <= 2) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = (__fpclassifyd(x) == 1) ? 'N' : 'I';
        return;
    }
    if (sign) {
        x = -x;
    }
    frac = func_02016cf4(x, &exp);
    n = 53 - ctz(frac);
    func_02017414(&pow_d, exp - n);
    func_02017128(&int_d, _ll_ufrom_d(func_02016db0(frac, n)));
    MslDecimal_MultiplySignificands(d, &int_d, &pow_d);
    d->sign = sign;
}
