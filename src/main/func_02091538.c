#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *data_0212eec8;
extern void func_020914b4();
void func_02091538(void)
{
    s32 i = 0;
    goto cond;
body:
    func_020914b4(data_0212eec8->s[i]);
    data_0212eec8->s[i] = -1;
    i++;
cond:
    if (i < 12) goto body;
}
