#include "types.h"

extern double _dadd(double, double);
extern double _dmul(double, double);
extern double _dsub(double, double);
extern double _ddiv(double, double);
extern double fabs(double);
// linker-alias: gMslAtanHighPartsAndCoefficients gMslAtanLowParts 0x20 .rodata
const double gMslAtanLowParts[19] = {
    2.2698777452961687e-17, 3.061616997868383e-17, 1.3903311031230998e-17, 6.123233995736766e-17,
    0.4636476090008061, 0.7853981633974483, 0.982793723247329, 1.5707963267948966,
    0.3333333333333293, -0.19999999999876483, 0.14285714272503466, -0.11111110405462356,
    0.09090887133436507, -0.0769187620504483, 0.06661073137387531, -0.058335701337905735,
    0.049768779946159324, -0.036531572744216916, 0.016285820115365782,
};


#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(u32 *)&(x))

#define atanlo gMslAtanLowParts
#define atanhi (gMslAtanLowParts + 4)
#define polynomialCoefficients (gMslAtanLowParts + 8)
#define HI3 gMslAtanLowParts[7]
#define LO3 gMslAtanLowParts[3]

double atan(double x)
{
    double w, s1, s2, z;
    s32 inputHighWord, reductionIndex, inputMagnitudeHighWord;

    inputHighWord = HI(x);
    inputMagnitudeHighWord = inputHighWord & 0x7fffffff;
    if (inputMagnitudeHighWord >= 0x44100000) {
        if (inputMagnitudeHighWord > 0x7ff00000 || (inputMagnitudeHighWord == 0x7ff00000 && LO(x) != 0)) {
            return x + x;
        }
        if (inputHighWord > 0) {
            return HI3 + LO3;
        }
        return -HI3 - LO3;
    }
    if (inputMagnitudeHighWord < 0x3fdc0000) {
        if (inputMagnitudeHighWord < 0x3e200000) {
            if (1.0e300 + x > 1.0) {
                return x;
            }
        }
        reductionIndex = -1;
    } else {
        x = fabs(x);
        if (inputMagnitudeHighWord < 0x3ff30000) {
            if (inputMagnitudeHighWord < 0x3fe60000) {
                reductionIndex = 0;
                x = (2.0 * x - 1.0) / (2.0 + x);
            } else {
                reductionIndex = 1;
                x = (x - 1.0) / (x + 1.0);
            }
        } else {
            if (inputMagnitudeHighWord < 0x40038000) {
                reductionIndex = 2;
                x = (x - 1.5) / (1.0 + 1.5 * x);
            } else {
                reductionIndex = 3;
                x = -1.0 / x;
            }
        }
    }
    z = x * x;
    w = z * z;
    s1 = z * (polynomialCoefficients[0] + w * (polynomialCoefficients[2] + w * (polynomialCoefficients[4] + w * (polynomialCoefficients[6] + w * (polynomialCoefficients[8] + w * polynomialCoefficients[10])))));
    s2 = w * (polynomialCoefficients[1] + w * (polynomialCoefficients[3] + w * (polynomialCoefficients[5] + w * (polynomialCoefficients[7] + w * polynomialCoefficients[9]))));
    if (reductionIndex < 0) {
        return x - x * (s1 + s2);
    }
    z = atanhi[reductionIndex] - ((x * (s1 + s2) - atanlo[reductionIndex]) - x);
    return (inputHighWord < 0) ? -z : z;
}
