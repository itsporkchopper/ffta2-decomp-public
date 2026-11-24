#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

extern struct {
    E e[32];
    s32 n;
} data_02127d0c;
extern E data_02127efc;
extern void Efx_ReleaseInstance(s32);

E *EfxCommon_AcquireHandleEntry(u32 unused)
{
    s32 i;
    s32 j;

    i = 0;
    goto cond;
body:
    if (data_02127d0c.e[i].a == 0) {
        goto done;
    }
    i++;
cond:
    if (i < 32) goto body;
done:
    if (i != 32) {
        return &data_02127d0c.e[i];
    }
    Efx_ReleaseInstance(data_02127d0c.e[0].b);
    j = 0;
    goto cond2;
body2:
    data_02127d0c.e[j++] = data_02127d0c.e[j];
cond2:
    if (j < 31) goto body2;
    return &data_02127efc;
}
