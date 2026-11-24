#include "types.h"
extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Mem_AllocTailByCategory(u32, u32);
extern void Efx_ReadCommonResource(u32, u32, u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_CreateResourceGroup(void *);
extern void Efx_ParseResource(u32, u32);
extern void Mem_FreeAny(u32);
void EfxCommon_LoadResourceBundle(u32 a)
{
    struct { u8 b0; u8 p1[3]; u16 h4; u8 rest[0x246]; } s;
    u32 r5 = Efx_GetResourceFileSize(a, 1);
    u32 r4 = Mem_AllocTailByCategory(r5, 1);
    Efx_ReadCommonResource(a, 0, r5, r4);
    MI_CpuFill8(&s, 0, 0x24c);
    s.b0 = 2;
    s.h4 = 0;
    Efx_CreateResourceGroup(&s);
    Efx_ParseResource(r4, r5);
    Mem_FreeAny(r4);
}
