#include "types.h"

extern const s32 data_ov003_0213ee0c[];
extern double func_02017008(double a, double b);

s32 func_ov003_02139c14(float a, float b, float c, float d)
{
    float step;
    float ang;
    float lo;
    s32 i;
    double t1 = b - d;
    double t2 = a - c;
    ang = func_02017008(t1, t2);
    lo = -2.748893f;
    i = 0;
    step = 0.785398f;
    goto test;
body:
    {
        float hi = step + lo;
        if (lo <= ang && ang < hi) {
            goto done;
        }
        lo = lo + step;
        i++;
    }
test:
    if (i < 7) goto body;
done:
    return data_ov003_0213ee0c[i];
}
