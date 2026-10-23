#include "types.h"
typedef struct { u8 a; u8 p[3]; } A;
typedef struct { u16 a; u16 p; } C;
extern A data_0212ef62[];
extern A data_0212ef63[];
extern C data_0212ef64[];
void func_02093e24(void)
{
    s32 i = 0;
    u8 ff = 0xff;
    goto cond;
body:
    data_0212ef62[i].a = ff;
    data_0212ef63[i].a = 0;
    data_0212ef64[i].a = 0;
    i++;
cond:
    if (i < 20) goto body;
}
