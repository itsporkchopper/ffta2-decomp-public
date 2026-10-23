#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *data_0212eec8;
void func_02091340(void)
{
    s32 i;
    if (data_0212eec8 == 0) return;
    i = 0;
    goto cond;
body:
    data_0212eec8->s[i] = -1;
    i++;
cond:
    if (i < 12) goto body;
}
