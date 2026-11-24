#include "types.h"

extern double __ieee754_pow(double);

double pow(double x)
{
    return __ieee754_pow(x);
}
