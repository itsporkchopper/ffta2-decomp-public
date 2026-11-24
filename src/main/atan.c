#include "types.h"

extern double _dadd(double, double);
extern double _dmul(double, double);
extern double _dsub(double, double);
extern double _ddiv(double, double);
extern double fabs(double);
extern const double gMslAtanLowParts[];
extern const double gMslAtanHighPartsAndCoefficients[];

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(u32 *)&(x))

#define atanlo gMslAtanLowParts
#define atanhi gMslAtanHighPartsAndCoefficients
#define aT (gMslAtanLowParts + 8)
#define HI3 gMslAtanLowParts[7]
#define LO3 gMslAtanLowParts[3]

double atan(double x)
{
    double w, s1, s2, z;
    s32 hx, id, ix;

    hx = HI(x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x44100000) {
        if (ix > 0x7ff00000 || (ix == 0x7ff00000 && LO(x) != 0)) {
            return x + x;
        }
        if (hx > 0) {
            return HI3 + LO3;
        }
        return -HI3 - LO3;
    }
    if (ix < 0x3fdc0000) {
        if (ix < 0x3e200000) {
            if (1.0e300 + x > 1.0) {
                return x;
            }
        }
        id = -1;
    } else {
        x = fabs(x);
        if (ix < 0x3ff30000) {
            if (ix < 0x3fe60000) {
                id = 0;
                x = (2.0 * x - 1.0) / (2.0 + x);
            } else {
                id = 1;
                x = (x - 1.0) / (x + 1.0);
            }
        } else {
            if (ix < 0x40038000) {
                id = 2;
                x = (x - 1.5) / (1.0 + 1.5 * x);
            } else {
                id = 3;
                x = -1.0 / x;
            }
        }
    }
    z = x * x;
    w = z * z;
    s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
    s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
    if (id < 0) {
        return x - x * (s1 + s2);
    }
    z = atanhi[id] - ((x * (s1 + s2) - (gMslAtanHighPartsAndCoefficients - 4)[id]) - x);
    return (hx < 0) ? -z : z;
}
