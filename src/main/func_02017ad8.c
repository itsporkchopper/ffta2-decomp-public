#include "types.h"

extern double func_02016cf4(double, s32 *);
extern double func_02016db0(double, s32);

double func_02017ad8(double x, s32 n)
{
    s32 e;

    x = func_02016cf4(x, &e);
    e += n;
    return func_02016db0(x, e);
}
