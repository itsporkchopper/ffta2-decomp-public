#include "types.h"

typedef struct {
    u8 b0;
    u8 pad1;
    u16 pad2;
    u16 h4;
    u8 pad6[0x24c - 6];
} B;

extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Mem_AllocTailByCategory(u32, u32);
extern void Efx_ReadCommonResource(u32, u32, u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_CreateResourceGroup(void *);
extern void Efx_ParseResource(u32, u32);
extern void Mem_FreeAny(u32);
extern void EfxCommon_LoadAuxiliaryResources(void);

void EfxCommon_LoadDefaultResources(void)
{
    B b;
    u32 r5;
    u32 r4;

    r5 = Efx_GetResourceFileSize(0, 1);
    r4 = Mem_AllocTailByCategory(r5, 2);
    Efx_ReadCommonResource(0, 0, r5, r4);
    MI_CpuFill8(&b, 0, 0x24c);
    b.b0 = 2;
    b.h4 = 0;
    Efx_CreateResourceGroup(&b);
    Efx_ParseResource(r4, r5);
    Mem_FreeAny(r4);
    EfxCommon_LoadAuxiliaryResources();
}
