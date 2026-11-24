#include "types.h"

typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern void *Mem_AllocByCategory(s32, s32);
extern void EfxSequenceResource_InitDescriptor(void *);
extern void EfxSequenceResource_ResetDescriptor(void *, s32);

void *EfxSequenceResource_GetOrCreate(s32 i)
{
    void *p;
    if (i != 0) {
        p = data_02128f34->e[i];
        if (p != 0) return p;
        goto alloc;
    } else {
        i = 1;
        goto cond;
body:
        if (data_02128f34->e[i] == 0) {
alloc:
            p = Mem_AllocByCategory(0x6c, 0);
            if (p == 0) return 0;
            EfxSequenceResource_InitDescriptor(p);
            EfxSequenceResource_ResetDescriptor(p, i);
            data_02128f34->e[i] = p;
            data_02128f34->f0++;
            return p;
        }
        i++;
cond:
        if (i < 0x80) goto body;
    }
    return 0;
}
