#include "types.h"

extern double frexp(double, s32 *);
extern double ldexp(double, s32);

double scalbn(double x, s32 n)
{
    s32 e;

    x = frexp(x, &e);
    e += n;
    return ldexp(x, e);
}
