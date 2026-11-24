#include "types.h"

extern void *Mem_AllocByCategory(s32, s32);
typedef struct { u8 pad[0x2c]; void *p[16]; } O;
extern void EfxCommandResource_Init(void);
extern void EfxCommandResource_Reset(void *, s32);

void *EfxCommandResource_GetOrCreate(O *o, s32 i)
{
    if (i != 0) {
        if (o->p[i] != 0) return o->p[i];
        goto alloc;
    } else {
        i = 0;
        goto cond;
body:
        if (o->p[i] == 0) {
alloc:
            o->p[i] = Mem_AllocByCategory(0x54, 0);
            if (o->p[i] == 0) return 0;
            EfxCommandResource_Init();
            EfxCommandResource_Reset(o->p[i], i);
            return o->p[i];
        }
        i++;
cond:
        if (i < 0x10) goto body;
    }
    return 0;
}
