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

extern s32 __signbitd(double);
extern s32 __fpclassifyd(double);
extern double frexp(double, s32 *);
extern double ldexp(double, s32);
extern u32 __msl_generic_count_bits64(u64);
extern u64 _ll_ufrom_d(double);
extern void MslDecimal_ConvertPowerOfTwo(decimal *, s32);
extern void MslDecimal_ConvertUnsigned64(decimal *, u64);
extern void MslDecimal_MultiplySignificands(decimal *, const decimal *, const decimal *);


static inline s32 ctz64(u64 x) { return __msl_generic_count_bits64((x & -x) - 1); }
static inline s32 ctz(double x) { return ctz64(0x0010000000000000ULL | *(u64 *)&x); }
void MslDecimal_ConvertDoubleDigits(decimal *d, double x)
{
    s8 sign;
    double frac;
    s32 n;
    decimal int_d;
    decimal pow_d;
    s32 exp;

    sign = (__signbitd(x) != 0);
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
    frac = frexp(x, &exp);
    n = 53 - ctz(frac);
    MslDecimal_ConvertPowerOfTwo(&pow_d, exp - n);
    MslDecimal_ConvertUnsigned64(&int_d, _ll_ufrom_d(ldexp(frac, n)));
    MslDecimal_MultiplySignificands(d, &int_d, &pow_d);
    d->sign = sign;
}
