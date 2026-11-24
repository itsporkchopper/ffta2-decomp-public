#include "types.h"

extern double __ieee754_fmod(double);

double fmod(double x)
{
    return __ieee754_fmod(x);
}
