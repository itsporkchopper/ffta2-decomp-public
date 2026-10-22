#include "types.h"

extern double func_02017b04(double, double);
extern double func_0201a144(double, double);
extern double func_02016b14(double);
extern double func_020163d4(double);

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(u32 *)&(x))

#define PI 3.141592653589793
#define PI_LO 1.2246467991473532e-16
#define PI_O_2 1.5707963267948966
#define PI_O_4 0.7853981633974483
#define THREE_PI_O_4 2.356194490192345

double func_02014ad4(double y, double x)
{
    double z;
    s32 k, m, hx, hy, ix, iy;
    u32 lx, ly;

    hx = HI(x);
    ix = hx & 0x7fffffff;
    lx = LO(x);
    hy = HI(y);
    ly = *(volatile u32 *)&y;
    iy = hy & 0x7fffffff;
    
    if ((ix | ((lx | -lx) >> 31)) > 0x7ff00000 || (iy | ((ly | -ly) >> 31)) > 0x7ff00000) {
        return x + y;
    }
    if (((hx - 0x3ff00000) | lx) == 0) {
        return func_020163d4(y);
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
    if ((iy | ly) == 0) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return PI;
        case 3:
            return -PI;
        }
    }
    if ((ix | lx) == 0) {
        return (hy < 0) ? -PI_O_2 : PI_O_2;
    }
    if (ix == 0x7ff00000) {
        if (iy == 0x7ff00000) {
            switch (m) {
            case 0:
                return PI_O_4;
            case 1:
                return -PI_O_4;
            case 2:
                return THREE_PI_O_4;
            case 3:
                return -THREE_PI_O_4;
            }
        } else {
            switch (m) {
            case 0:
                return 0.0;
            case 1:
                return -0.0;
            case 2:
                return PI;
            case 3:
                return -PI;
            }
        }
    }
    if (iy == 0x7ff00000) {
        return (hy < 0) ? -PI_O_2 : PI_O_2;
    }
    k = (iy - ix) >> 20;
    if (k > 60) {
        z = PI_O_2;
    } else if (hx < 0 && k < -60) {
        z = 0.0;
    } else {
        z = func_020163d4(func_02016b14(func_0201a144(y, x)));
    }
    switch (m) {
    case 0:
        return z;
    case 1:
        HI(z) ^= 0x80000000;
        return z;
    case 2:
        return PI - (z - PI_LO);
    default:
        return (z - PI_LO) - PI;
    }
}
