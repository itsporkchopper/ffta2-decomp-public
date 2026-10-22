#include "types.h"

extern double func_02017b04(double, double);
extern double func_02018074(double, double);
extern double func_0201858c(double, double);
extern double func_0201a144(double, double);
extern double func_020183d8(double);
extern const float data_0211bacc;

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(s32 *)&(x))

#define PS0 0.16666666666666666
#define PS1 -0.3255658186224009
#define PS2 0.20121253213486293
#define PS3 -0.04005553450067941
#define PS4 0.0007915349942898145
#define PS5 3.479331075960212e-05
#define QS1 -2.403394911734414
#define QS2 2.0209457602335057
#define QS3 -0.6882839716054533
#define QS4 0.07703815055590194
#define PIO2_LO 6.123233995736766e-17
#define PIO2_HI 1.5707963267948966
#define PI 3.141592653589793


double func_020142dc(double x)
{
    double z, p, q, r, w, s, c, df;
    s32 hx, ix;

    hx = HI(x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x3ff00000) {
        if (((ix - 0x3ff00000) | LO(x)) == 0) {
            if (hx > 0) {
                return 0.0;
            }
            return PI;
        }
        return (double)data_0211bacc;
    }
    if (ix < 0x3fe00000) {
        if (ix <= 0x3c600000) {
            return PIO2_HI;
        }
        z = x * x;
        p = z * (PS0 + z * (PS1 + z * (PS2 + z * (PS3 + z * (PS4 + z * PS5)))));
        q = 1.0 + z * (QS1 + z * (QS2 + z * (QS3 + z * QS4)));
        r = p / q;
        return PIO2_HI - (x - (PIO2_LO - x * r));
    } else if (hx < 0) {
        z = (1.0 + x) * 0.5;
        p = z * (PS0 + z * (PS1 + z * (PS2 + z * (PS3 + z * (PS4 + z * PS5)))));
        q = 1.0 + z * (QS1 + z * (QS2 + z * (QS3 + z * QS4)));
        s = func_020183d8(z);
        r = p / q;
        w = r * s - PIO2_LO;
        return PI - 2.0 * (s + w);
    } else {
        z = (1.0 - x) * 0.5;
        s = func_020183d8(z);
        df = s;
        LO(df) = 0;
        c = (z - df * df) / (s + df);
        p = z * (PS0 + z * (PS1 + z * (PS2 + z * (PS3 + z * (PS4 + z * PS5)))));
        q = 1.0 + z * (QS1 + z * (QS2 + z * (QS3 + z * QS4)));
        r = p / q;
        w = r * s + c;
        return 2.0 * (df + w);
    }
}
