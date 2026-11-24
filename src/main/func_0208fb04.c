#include "types.h"
typedef struct { u8 p[0x5e]; s16 f5e, f60, f62, f64; } G;
extern G *data_0212eea8;
extern s32 Map_IsTileDataReady(void);
s32 func_0208fb04(s16 *a)
{
    if (Map_IsTileDataReady() == 0) return 0;
    a[0] = data_0212eea8->f5e;
    a[2] = data_0212eea8->f62;
    a[1] = data_0212eea8->f60;
    a[3] = data_0212eea8->f64;
    return 1;
}
