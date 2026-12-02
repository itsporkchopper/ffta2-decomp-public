#include "types.h"

extern double _dsqrt(double);
extern double fabs(double);
extern double scalbn(double, s32);
extern const float gMslFloatNaN;
extern s32 gMslErrno;
const double gMslPowReductionBases[2] = {
    1.0, 1.5,
};
const double gMslPowLog2HighParts[2] = {
    0.0, 0.5849624872207642,
};
const double gMslPowLog2LowParts[2] = {
    0.0, 1.350039202129749e-08,
};

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(u32 *)&(x))

#define L1 0.5999999999999946
#define L2 0.4285714285785502
#define L3 0.33333332981837743
#define L4 0.272728123808534
#define L5 0.23066074577556175
#define L6 0.20697501780033842
#define CP 0.9617966939259756
#define CP_H 0.9617967009544373
#define CP_L -7.028461650952758e-09
#define IVLN2 1.4426950408889634
#define IVLN2_H 1.4426950216293335
#define IVLN2_L 1.9259629911266175e-08
#define HUGE_V 1e+300
#define TINY_V 1e-300
#define OVT 8.008566259537294e-17
#define LG2_H 0.6931471824645996
#define LG2 0.6931471805599453
#define LG2_L -1.904654299957768e-09
#define P1 0.16666666666666602
#define P2 -0.0027777777777015593
#define P3 6.613756321437934e-05
#define P4 -1.6533902205465252e-06
#define P5 4.1381367970572385e-08
#define TWO53 9007199254740992.0

double __ieee754_pow(double x, double y)
{
    double z, ax, z_h, z_l, p_h, p_l;
    double y1, t1, t2, r, s, t, u, v, w;
    s32 i, j, k, yisint, n, m;
    s32 hx, hy, ix, iy;
    u32 lx, ly;

    hx = HI(x);
    lx = LO(x);
    hy = HI(y);
    ly = LO(y);
    ix = hx & 0x7fffffff;
    iy = hy & 0x7fffffff;

    if ((iy | ly) == 0) {
        return 1.0;
    }

    if (ix > 0x7ff00000 || (ix == 0x7ff00000 && lx != 0) || iy > 0x7ff00000 ||
        (iy == 0x7ff00000 && ly != 0)) {
        return x + y;
    }

    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) {
            yisint = 2;
        } else if (iy >= 0x3ff00000) {
            k = (iy >> 20) - 0x3ff;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((u32)(j << (52 - k)) == ly) {
                    yisint = 2 - (j & 1);
                }
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) {
                    yisint = 2 - (j & 1);
                }
            }
        }
    }

    if (ly == 0) {
        if (iy == 0x7ff00000) {
            if (((ix - 0x3ff00000) | lx) == 0) {
                return y - y;
            } else if (ix >= 0x3ff00000) {
                return (hy >= 0) ? y : 0.0;
            } else {
                return (hy < 0) ? -y : 0.0;
            }
        }
        if (iy == 0x3ff00000) {
            if (hy < 0) {
                return 1.0 / x;
            } else {
                return x;
            }
        }
        if (hy == 0x40000000) {
            return x * x;
        }
        if (hy == 0x3fe00000) {
            if (hx >= 0) {
                return _dsqrt(x);
            }
        }
    }

    ax = fabs(x);
    if (lx == 0) {
        if (ix == 0x7ff00000 || ix == 0 || ix == 0x3ff00000) {
            z = ax;
            if (hy < 0) {
                z = 1.0 / z;
            }
            if (hx < 0) {
                if (((ix - 0x3ff00000) | yisint) == 0) {
                    z = (z - z) / (z - z);
                } else if (yisint == 1) {
                    z = -z;
                }
            }
            return z;
        }
    }

    m = (hx >> 31) + 1;

    if ((m | yisint) == 0) {
        gMslErrno = 0x21;
        return (double)gMslFloatNaN;
    }

    if (iy > 0x41e00000) {
        if (iy > 0x43f00000) {
            if (ix <= 0x3fefffff) {
                return (hy < 0) ? HUGE_V * HUGE_V : TINY_V * TINY_V;
            }
            if (ix >= 0x3ff00000) {
                return (hy > 0) ? HUGE_V * HUGE_V : TINY_V * TINY_V;
            }
        }
        if (ix < 0x3fefffff) {
            return (hy < 0) ? HUGE_V * HUGE_V : TINY_V * TINY_V;
        }
        if (ix > 0x3ff00000) {
            return (hy > 0) ? HUGE_V * HUGE_V : TINY_V * TINY_V;
        }
        t = x - 1.0;
        w = (t * t) * (0.5 - t * (0.3333333333333333333333 - t * 0.25));
        u = IVLN2_H * t;
        v = t * IVLN2_L - w * IVLN2;
        t1 = u + v;
        LO(t1) = 0;
        t2 = v - (t1 - u);
    } else {
        double s2, s_h, s_l, t_h, t_l;
        n = 0;
        if (ix < 0x00100000) {
            ax *= TWO53;
            n -= 53;
            ix = HI(ax);
        }
        n += ((ix) >> 20) - 0x3ff;
        j = ix & 0x000fffff;
        ix = j | 0x3ff00000;
        if (j <= 0x3988E) {
            k = 0;
        } else if (j < 0xBB67A) {
            k = 1;
        } else {
            k = 0;
            n += 1;
            ix -= 0x00100000;
        }
        HI(ax) = ix;

        u = ax - gMslPowReductionBases[k];
        v = 1.0 / (ax + gMslPowReductionBases[k]);
        s = u * v;
        s_h = s;
        LO(s_h) = 0;
        t_h = 0.0;
        HI(t_h) = ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18);
        t_l = ax - (t_h - gMslPowReductionBases[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = s * s;
        r = s2 * s2 * (L1 + s2 * (L2 + s2 * (L3 + s2 * (L4 + s2 * (L5 + s2 * L6)))));
        r += s_l * (s_h + s);
        s2 = s_h * s_h;
        t_h = 3.0 + s2 + r;
        LO(t_h) = 0;
        t_l = r - ((t_h - 3.0) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * s;
        p_h = u + v;
        LO(p_h) = 0;
        p_l = v - (p_h - u);
        z_h = CP_H * p_h;
        z_l = gMslPowLog2LowParts[k] + (CP_L * p_h + p_l * CP);
        t = (double)n;
        t1 = (((z_h + z_l) + gMslPowLog2HighParts[k]) + t);
        LO(t1) = 0;
        t2 = z_l - (((t1 - t) - gMslPowLog2HighParts[k]) - z_h);
    }

    s = 1.0;
    if ((m | (yisint - 1)) == 0) {
        s = -1.0;
    }

    y1 = y;
    LO(y1) = 0;
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    j = HI(z);
    i = LO(z);
    if (j >= 0x40900000) {
        if (((j - 0x40900000) | i) != 0) {
            return s * HUGE_V * HUGE_V;
        } else {
            if (p_l + OVT > z - p_h) {
                return s * HUGE_V * HUGE_V;
            }
        }
    } else if ((j & 0x7fffffff) >= 0x4090cc00) {
        if (((j - 0xc090cc00) | i) != 0) {
            return s * TINY_V * TINY_V;
        } else {
            if (p_l <= z - p_h) {
                return s * TINY_V * TINY_V;
            }
        }
    }

    i = j & 0x7fffffff;
    k = (i >> 20) - 0x3ff;
    n = 0;
    if (i > 0x3fe00000) {
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7fffffff) >> 20) - 0x3ff;
        t = 0.0;
        HI(t) = (n & ~(0x000fffff >> k));
        n = ((n & 0x000fffff) | 0x00100000) >> (20 - k);
        if (j < 0) {
            n = -n;
        }
        p_h -= t;
    }
    t = p_l + p_h;
    LO(t) = 0;
    u = t * LG2_H;
    v = (p_l - (t - p_h)) * LG2;
    v = v + t * LG2_L;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (P1 + t * (P2 + t * (P3 + t * (P4 + t * P5))));
    r = (z * t1) / (t1 - 2.0) - (w + z * w);
    z = 1.0 - (r - z);
    j = HI(z);
    j += (n << 20);
    if ((j >> 20) <= 0) {
        z = scalbn(z, n);
    } else {
        HI(z) += (n << 20);
    }
    return s * z;
}
