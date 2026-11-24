#include "types.h"

extern double __ieee754_atan2(double);

double atan2(double x)
{
    return __ieee754_atan2(x);
}
