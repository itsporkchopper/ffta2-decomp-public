#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 g;
} E;

extern E data_02127f28[8];
extern s32 EfxMap_FindSharedResourceGroup(u32, E *);
extern void Efx_ReleaseResourceGroup(u32);
extern void Efx_ReleaseInstance(u32);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void EfxMap_ReleaseInstance(u32 key)
{
    s32 i = 0;
    E *t = data_02127f28;
    E *e;
    s32 j;
    goto cond;
body:
    e = &t[i];
    if (e->a == 0) {
        return;
    }
    if (e->d == key) {
        if (EfxMap_FindSharedResourceGroup(e->b, e) == 0) {
            Efx_ReleaseResourceGroup(e->c);
        } else {
            Efx_ReleaseInstance(e->d);
        }
        goto cond2;
    body2:
        j = i;
        i++;
        e = &data_02127f28[i];
        t = &data_02127f28[j];
        *t = *e;
        if (data_02127f28[j].a == 0) goto done;
    cond2:
        if (i < 7) goto body2;
    done:
        data_02127f28[7].a = 0;
        return;
    }
    i++;
cond:
    if (i < 8) goto body;
}
