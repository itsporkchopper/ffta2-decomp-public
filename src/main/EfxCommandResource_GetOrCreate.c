#include "types.h"

extern void *Mem_AllocByCategory(s32, s32);
typedef struct { u8 pad[0x2c]; void *commandResources[16]; } O;
extern void EfxCommandResource_Init(void);
extern void EfxCommandResource_Reset(void *, s32);

void *EfxCommandResource_GetOrCreate(O *descriptor, s32 commandIndex)
{
    if (commandIndex != 0) {
        if (descriptor->commandResources[commandIndex] != 0) return descriptor->commandResources[commandIndex];
        goto alloc;
    } else {
        commandIndex = 0;
        goto cond;
body:
        if (descriptor->commandResources[commandIndex] == 0) {
alloc:
            descriptor->commandResources[commandIndex] = Mem_AllocByCategory(0x54, 0);
            if (descriptor->commandResources[commandIndex] == 0) return 0;
            EfxCommandResource_Init();
            EfxCommandResource_Reset(descriptor->commandResources[commandIndex], commandIndex);
            return descriptor->commandResources[commandIndex];
        }
        commandIndex++;
cond:
        if (commandIndex < 0x10) goto body;
    }
    return 0;
}
