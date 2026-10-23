#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
extern u8 *data_0212e4a4;
void func_02083834(V4 v, s16 a, s16 b, s16 c, s16 d)
{
    if (data_0212e4a4 == 0) return;
    data_0212e4a4[0x1212] = 1;
    *(V4 *)(data_0212e4a4 + 0x1214) = v;
    *(s16 *)(data_0212e4a4 + 0x1224) = a;
    *(s16 *)(data_0212e4a4 + 0x1226) = b;
    *(s16 *)(data_0212e4a4 + 0x1228) = c;
    *(s16 *)(data_0212e4a4 + 0x122a) = d;
}
