#include "types.h"
typedef struct { u8 a; u8 p[3]; } A;
extern A data_0212ef62[];
extern A data_0212ef63[];
void func_02093e70(s32 i)
{
    if (data_0212ef62[i].a == 0xff) return;
    data_0212ef63[i].a = 0;
    data_0212ef62[i].a = 0xff;
}
