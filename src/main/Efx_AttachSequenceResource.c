#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern H *gEfxCurrentSequenceSlots;
extern void *Mem_AllocTailByCategory(s32, s32);
extern void EfxSequence_Init(void *, void *);

void Efx_AttachSequenceResource(s32 id)
{
    s32 i;
    if (data_02128f34->e[id] == 0) return;
    i = 0;
    {
        H *h = gEfxCurrentSequenceSlots;
        goto cond;
body:
        if (h->a[i] == 0) {
            gEfxCurrentSequenceSlots->a[i] = Mem_AllocTailByCategory(0x78, 0);
            EfxSequence_Init(gEfxCurrentSequenceSlots->a[i], data_02128f34->e[id]);
            return;
        }
        i++;
cond:
        if (i < 0x10) goto body;
    }
}
