#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *data_0212eec8;
void func_02091340(void)
{
    s32 i;
    if (data_0212eec8 == 0) return;
    for (i = 0; i < 12; i++) data_0212eec8->s[i] = -1;
}
