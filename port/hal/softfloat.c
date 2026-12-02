/* mwcc's runtime helpers for float, double and long arithmetic, which the
 * DS has no FPU for, on the canonical bit-level ABI the rewrite converts
 * every caller to (tools/native/references/emit.py softfloat_call): a float
 * is passed and returned as its 32-bit pattern, a double as its 64-bit
 * pattern, integers as words or 64-bit words. The conversions are
 * transcribed bit for bit from the ROM's assembly (src/main/<name>.s);
 * the arithmetic uses the host's IEEE round-to-nearest-even operations,
 * which give the helpers' results, with the helpers' own NaN patterns and
 * special cases where they differ (each noted at the function). */
#include "hal.h"
#include "hal_arm.h"

static inline float f_of(u32 u) { return khdays_u2f(u); }
static inline u32 u_of(float f) { return khdays_f2u(f); }
static inline double d_of(u64 u) { return khdays_u2d(u); }
static inline u64 u_ofd(double d) { return khdays_d2u(d); }
static inline int f_nan(u32 u) { return (u & 0x7fffffffu) > 0x7f800000u; }
static inline int d_nan(u64 u) { return (u & 0x7fffffffffffffffull) > 0x7ff0000000000000ull; }

/* round a normalised 32-bit significand (top bit set, low 8 bits the
 * rounding bits) packed as sign | exp << 23 | mantissa: the ROM's tail of
 * _fflt/_ffltu/_fadd, nearest-even */
static u32 f_round(u32 sign, u32 exp, u32 sig)
{
    u32 low = sig & 0xff;
    u32 r = sign | (sig + sig) >> 9 | exp << 23;
    if (low == 0 || !(low & 0x80))
        return r;
    if ((low & 0x7f) || (r & 1))
        r++;
    return r;
}

/* ---- conversions (bit for bit) ---- */

/* src/main/_ffix.s: float -> s32, toward zero; |x| >= 2^31, inf and NaN
 * saturate by sign (0x7fffffff / 0x80000000) */
u32 _ffix(u32 x)
{
    u32 e = 0x9e - ((x & 0x7fffffffu) >> 23);
    if ((s32)e <= 0)
        return ~(u32)((s32)x >> 31) + 0x80000000u;
    u32 r = arm_lsr((x << 8) | 0x80000000u, e);
    return (s32)x < 0 ? -r : r;
}

/* src/main/_ffixu.s: float -> u32, toward zero; negative (to -inf) gives
 * 0, a negative NaN 0xffffffff; >= 2^32, +inf and +NaN 0xffffffff */
u32 _ffixu(u32 x)
{
    if (x & 0x80000000u)
        return 0xff000000u >= (x << 1) ? 0 : 0xffffffffu;
    u32 e = 0x9e - (x >> 23);
    if ((s32)e < 0)
        return 0xffffffffu;
    return arm_lsr((x << 8) | 0x80000000u, e);
}

/* src/main/_fflt.s: s32 -> float, nearest-even */
u32 _fflt(u32 x)
{
    u32 sign = x & 0x80000000u;
    if (sign)
        x = -x;
    if (x == 0)
        return 0;
    u32 z = arm_clz(x);
    return f_round(sign, 0x9e - z, x << z);
}

/* src/main/_ffltu.s: u32 -> float, nearest-even */
u32 _ffltu(u32 x)
{
    if (x == 0)
        return 0;
    u32 z = arm_clz(x);
    return f_round(0, 0x9e - z, x << z);
}

/* src/main/_dfix.s: double -> s32, toward zero; |x| < 1 gives 0, |x| >=
 * 2^31, inf and NaN saturate by sign */
u32 _dfix(u64 d)
{
    u32 lo = (u32)d, hi = (u32)(d >> 32);
    u32 e = 0x41e - ((hi & 0x7fffffffu) >> 20);
    if ((s32)e <= 0)
        return ~(u32)((s32)hi >> 31) + 0x80000000u;
    if ((s32)e >= 32)
        return 0;
    u32 r = ((hi << 11) | 0x80000000u | lo >> 21) >> e;
    return (s32)hi < 0 ? -r : r;
}

/* src/main/_dflt.s: s32 -> double (exact) */
u64 _dflt(u32 x)
{
    u32 sign = x & 0x80000000u;
    if (sign)
        x = -x;
    if (x == 0)
        return 0;
    u32 z = arm_clz(x);
    u32 m = x << z;
    u32 lo = m << 21;
    u32 hi = sign | (m + m) >> 12 | (0x41e - z) << 20;
    return (u64)hi << 32 | lo;
}

/* src/main/_dfltu.s: u32 -> double (exact) */
u64 _dfltu(u32 x)
{
    if (x == 0)
        return 0;
    u32 z = arm_clz(x);
    u32 m = x << z;
    u32 lo = m << 21;
    u32 hi = (m + m) >> 12 | (0x41e - z) << 20;
    return (u64)hi << 32 | lo;
}

/* src/main/_ll_ufrom_d.s: double -> u64, toward zero; negative (to -inf)
 * gives 0, a negative NaN all ones; >= 2^64, +inf and +NaN all ones */
u64 _ll_ufrom_d(u64 d)
{
    u32 lo = (u32)d, hi = (u32)(d >> 32);
    if (hi & 0x80000000u) {
        if (hi > 0xfff00000u || (hi == 0xfff00000u && lo != 0))
            return ~0ull;
        return 0;
    }
    u32 e = 0x43e - (hi >> 20);
    if ((s32)e < 0)
        return ~0ull;
    if ((s32)e >= 64)
        return 0;
    u32 m = (hi << 11) | 0x80000000u | lo >> 21;
    if ((s32)e > 32)
        return m >> (e - 32);
    u32 rhi = arm_lsr(m, e);
    u32 rlo = arm_lsr(lo << 11, e) | arm_lsl(m, 32 - e);
    return (u64)rhi << 32 | rlo;
}

/* src/main/_d2f.s: double -> float, nearest-even, denormal results kept;
 * a denormal double gives a signed zero, any NaN 0x7fffffff */
u32 _d2f(u64 d)
{
    u32 lo = (u32)d, hi = (u32)(d >> 32);
    u32 sign = hi & 0x80000000u;
    u32 e = (hi >> 20) & 0x7ff;
    if (e == 0)
        return sign;
    if (e == 0x7ff)
        return (lo | hi << 12) ? 0x7fffffffu : sign | 0x7f800000u;
    s32 fe = (s32)e - 0x380;
    if (fe <= 0) {
        if (fe < -23)
            return sign;
        if (fe == -23)
            return (lo | hi << 12) ? sign + 1 : sign;
        u32 sig = ((hi << 11) | 0x80000000u) >> 8 | lo >> 29;
        u32 sh = (u32)(1 - fe);
        u32 sticky = lo << 3;
        u32 r = sign | sig >> sh;
        u32 out = sig << (32 - sh);
        if (sticky)
            out |= 1;
        if (out == 0 || !(out & 0x80000000u))
            return r;
        if ((out << 1) || (r & 1))
            r++;
        return r;
    }
    if (fe >= 0xff)
        return sign | 0x7f800000u;
    u32 r = sign | (hi << 12) >> 9 | lo >> 29 | (u32)fe << 23;
    u32 rest = lo << 3;
    if (rest == 0 || !(rest & 0x80000000u))
        return r;
    if ((rest << 1) || (r & 1))
        r++;
    return r;
}

/* ---- float arithmetic ---- */

/* src/main/_fadd.s (and _fsub.s, which it enters for unlike signs): any NaN
 * result is 0x7fffffff */
u32 _fadd(u32 a, u32 b)
{
    u32 r = u_of(f_of(a) + f_of(b));
    return f_nan(r) ? 0x7fffffffu : r;
}

/* src/main/_fmul.s: any NaN result is 0x7fffffff */
u32 _fmul(u32 a, u32 b)
{
    u32 r = u_of(f_of(a) * f_of(b));
    return f_nan(r) ? 0x7fffffffu : r;
}

/* src/main/_fdiv.s: any NaN result is 0x7fffffff; x/0 is a signed inf */
u32 _fdiv(u32 a, u32 b)
{
    u32 r = u_of(f_of(a) / f_of(b));
    return f_nan(r) ? 0x7fffffffu : r;
}

/* src/main/_fsqrt.s: +inf, +0 and -0 return themselves; a NaN or a
 * negative argument returns x | 0x7fc00000 (its sign and payload kept) and
 * sets gMslErrno to 0x21 (EDOM). The ROM's store uses r4 without saving
 * it, so the DS caller's r4 also becomes 0x21; nothing native sees that. */
#define gMslErrno 0x02121990u
#define EDOM 0x21u
u32 _fsqrt(u32 a)
{
    if (a >= 0x7f800000u) {
        if (a == 0x7f800000u || a == 0x80000000u)
            return a;
        wr32(gMslErrno, EDOM);
        return a | 0x7fc00000u;
    }
    return u_of(__builtin_sqrtf(f_of(a)));
}

/* ---- double arithmetic ---- */

/* src/main/_dmul.s */
u64 _dmul(u64 a, u64 b)
{
    u64 r = u_ofd(d_of(a) * d_of(b));
    return d_nan(r) ? 0x7fffffffffffffffull : r;
}

/* src/main/_ddiv.s: finite nonzero operands (denormals normalised) divide
 * as IEEE; the special cases are the asm's own. "quiet a" is the asm's
 * r1 | 0x7ff80000 : r0 with a's words as it has them at that point: a
 * itself if a is zero, inf or NaN, else its significand words (the
 * exponent replaced by the implicit bit, or a denormal normalised). */
static u64 ddiv_quiet_a(u32 hi, u32 lo) { return (u64)(hi | 0x7ff80000u) << 32 | lo; }

/* L_0201a65c: a quiet NaN b is returned, a signalling one quiets a */
static u64 ddiv_nan_b(u32 ahi, u32 alo, u64 b)
{
    if ((u32)(b >> 32) & 0x80000u)
        return b;
    return ddiv_quiet_a(ahi, alo);
}

static int d_is_nan_words(u32 hi, u32 lo)
{
    u32 m = hi & 0x7fffffffu;
    return m > 0x7ff00000u || (m == 0x7ff00000u && lo != 0);
}

u64 _ddiv(u64 a, u64 b)
{
    u32 alo = (u32)a, ahi = (u32)(a >> 32), blo = (u32)b, bhi = (u32)(b >> 32);
    u32 ea = (ahi >> 20) & 0x7ff, eb = (bhi >> 20) & 0x7ff;
    u32 sign = (ahi ^ bhi) & 0x80000000u;
    int bzero = (blo | bhi << 1) == 0;
    int bnan = d_is_nan_words(bhi, blo);
    u32 r1, r0; /* a's words as the asm holds them for the b cases */
    if (ea == 0 || ea == 0x7ff) {
        if ((alo | ahi << 1) == 0) {
            if (bzero)
                return ddiv_quiet_a(ahi, alo);
            if (bnan)
                return ddiv_nan_b(ahi, alo, b);
            return (u64)sign << 32 | alo;
        }
        if (ea == 0x7ff) {
            if (alo | ahi << 12) {
                if (!(ahi & 0x80000u))
                    return ddiv_quiet_a(ahi, alo);
                if (bnan)
                    return ddiv_nan_b(ahi, alo, b);
                return a;
            }
            if ((bhi & 0x7fffffffu) < 0x7ff00000u)
                return (u64)(ahi ^ (bhi & 0x80000000u)) << 32 | alo;
            if (bnan)
                return ddiv_nan_b(ahi, alo, b);
            return ddiv_quiet_a(ahi, alo);
        }
        /* a denormal, normalised (L_0201a4f0 / L_0201a534) */
        u32 m = ahi << 12;
        if (m) {
            u32 z = arm_clz(m);
            u32 sh = 31 - z;
            r1 = (m << z) >> 11 | arm_lsr(alo, sh);
            r0 = arm_lsl(alo, 32 - sh);
        } else {
            u32 z = arm_clz(alo);
            r0 = alo << z;
            r1 = r0 >> 11;
            r0 <<= 21;
        }
    } else {
        r1 = (ahi & 0x000fffffu) | 0x00100000u;
        r0 = alo;
    }
    if (eb == 0 || eb == 0x7ff) {
        if (bzero)
            return (u64)(sign | 0x7ff00000u) << 32;
        if (eb == 0x7ff) {
            if (bnan)
                return ddiv_nan_b(r1, r0, b);
            return (u64)sign << 32;
        }
    }
    return u_ofd(d_of(a) / d_of(b));
}

/* src/main/_dsqrt.s: +inf, +0 and -0 return themselves; a NaN or a
 * negative argument returns x with its high word | 0x7ff80000 and sets
 * gMslErrno to 0x21 (EDOM) */
u64 _dsqrt(u64 a)
{
    u32 hi = (u32)(a >> 32), lo = (u32)a;
    if (hi >= 0x7ff00000u) {
        if (hi & 0x80000000u) {
            if ((hi & 0x7fffffffu) == 0 && lo == 0)
                return a;
        } else if ((lo | hi << 12) == 0)
            return a;
        wr32(gMslErrno, EDOM);
        return (u64)(hi | 0x7ff80000u) << 32 | lo;
    }
    return u_ofd(__builtin_sqrt(d_of(a)));
}

/* ---- integer division ---- */

/* src/main/_s32_div_f.s and _u32_div_f.s return the quotient in r0 and
 * the remainder in r1, and some callers read both (ItemInfoDetailView.c,
 * MslPrintf_FormatLong.c declare `u64 _u32_div_f` and take the remainder
 * as the high word), so these return quotient | remainder << 32; a caller
 * declaring a word result takes the quotient. */

/* signed: both toward zero (the remainder has the dividend's sign); a / 0
 * gives quotient a, remainder 0 (the |a| path negated back); computed
 * unsigned, so INT_MIN / -1 is INT_MIN, remainder 0 */
u64 _s32_div_f(u32 a, u32 b)
{
    u32 ua = (s32)a < 0 ? -a : a;
    u32 ub = (s32)b < 0 ? -b : b;
    u32 q = ub ? ua / ub : ua;
    u32 r = ub ? ua % ub : 0;
    if ((a ^ b) & 0x80000000u)
        q = -q;
    if ((s32)a < 0)
        r = -r;
    return (u64)r << 32 | q;
}

/* unsigned: a / 0 gives quotient a, remainder 0 (r1, the divisor) */
u64 _u32_div_f(u32 a, u32 b)
{
    if (b == 0)
        return a;
    return (u64)(a % b) << 32 | a / b;
}

/* src/main/_ll_udiv.s: a / 0 returns a */
u64 _ll_udiv(u64 a, u64 b) { return b ? a / b : a; }

/* src/main/_ll_udiv.s (_ull_mod shares it): a % 0 returns a */
u64 _ull_mod(u64 a, u64 b) { return b ? a % b : a; }
