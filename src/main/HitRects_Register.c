#include "types.h"
extern void *data_02131178[8];
void HitRects_Register(void *p)
{
    s32 i;
    if (p == 0) return;
    i = 0;
    goto c1;
b1:
    if (p == data_02131178[i]) return;
    i++;
c1:
    if (i < 8) goto b1;
    i = 0;
    goto c2;
b2:
    if (data_02131178[i] == 0) {
        data_02131178[i] = p;
        return;
    }
    i++;
c2:
    if (i < 8) goto b2;
}
