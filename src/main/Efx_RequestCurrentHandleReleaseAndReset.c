#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} data_02128014;
extern u8 data_02128050[];
extern s32 Efx_GetHandleStatus(u32);
extern void Efx_RequestHandleRelease(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Map_ResumeAllTextureAnimations(void);

u32 Efx_RequestCurrentHandleReleaseAndReset(void)
{
    if (data_02128014.w14 == 0) {
        return 1;
    }
    if (Efx_GetHandleStatus(data_02128014.w14) != 0) {
        Efx_RequestHandleRelease(data_02128014.w14);
    }
    data_02128014.w14 = 0;
    data_02128014.b18 = 0;
    data_02128014.b19 = 0;
    MI_CpuFill8(data_02128050, 0, 0x18);
    Map_ResumeAllTextureAnimations();
    return 1;
}
