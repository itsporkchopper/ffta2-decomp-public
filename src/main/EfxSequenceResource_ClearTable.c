#include "types.h"

typedef struct { u8 pad[1]; u8 f1; } O;
extern struct { u8 pad[3]; u8 flag : 1; u8 pad2[0x244]; void *f248; } *gEfxCurrentResourceGroup;
extern void Mem_FreeAny(void *);
extern void EfxSequenceResource_Release(s32);
extern void EfxSequenceResource_InitTable(void);

typedef struct { u8 pad[0x2c]; O *commandResources[16]; } E;
typedef struct { u32 count; E *descriptors[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;

void EfxSequenceResource_ClearTable(void)
{
    s32 i = 0;
    s32 j;
    E *descriptor;
    if (gEfxCurrentResourceGroup->flag) {
        goto c1;
b1:
        descriptor = gEfxCurrentSequenceResourceTable->descriptors[i];
        if (descriptor) {
            j = 0;
            goto c2;
b2:
            {
                O *commandResource = descriptor->commandResources[j];
                if (commandResource && commandResource->f1 == 0) Mem_FreeAny(commandResource);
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
        if (gEfxCurrentSequenceResourceTable->descriptors[i]) EfxSequenceResource_Release(i);
        i++;
c3:
        if (i < 0x80) goto b3;
    }
    EfxSequenceResource_InitTable();
}
