#include "types.h"

typedef struct { u8 pad[1]; u8 f1; } O;
extern struct { u8 pad[3]; u8 flag : 1; u8 pad2[0x244]; void *f248; } *gEfxCurrentResourceGroup;
extern void Mem_FreeAny(void *);
extern void EfxSequenceResource_Release(s32);
extern void EfxSequenceResource_InitTable(void);

typedef struct { u8 pad[0x2c]; O *o[16]; } E;
typedef struct { u32 f0; E *e[128]; } TT;
extern TT *data_02128f34;

void EfxSequenceResource_ClearTable(void)
{
    s32 i = 0;
    s32 j;
    E *e;
    if (gEfxCurrentResourceGroup->flag) {
        goto c1;
b1:
        e = data_02128f34->e[i];
        if (e) {
            j = 0;
            goto c2;
b2:
            {
                O *o = e->o[j];
                if (o && o->f1 == 0) Mem_FreeAny(o);
            }
            j++;
c2:
            if (j < 0x10) goto b2;
        }
        i++;
c1:
        if (i < 0x80) goto b1;
        if (gEfxCurrentResourceGroup->f248) {
            Mem_FreeAny(gEfxCurrentResourceGroup->f248);
            gEfxCurrentResourceGroup->f248 = 0;
        }
    } else {
        goto c3;
b3:
        if (data_02128f34->e[i]) EfxSequenceResource_Release(i);
        i++;
c3:
        if (i < 0x80) goto b3;
    }
    EfxSequenceResource_InitTable();
}
