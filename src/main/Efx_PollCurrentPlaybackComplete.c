#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} data_02128014;
extern s32 Efx_GetHandleStatus(u32);
extern s32 Efx_IsHandleSequenceActive(u32);
extern void Efx_RequestCurrentHandleReleaseAndReset(void);

u32 Efx_PollCurrentPlaybackComplete(void)
{
    if (data_02128014.w14 == 0) {
        return 0;
    }
    if (data_02128014.b18 == 1) {
        return 1;
    }
    if (Efx_GetHandleStatus(data_02128014.w14) == 5) {
        Efx_RequestCurrentHandleReleaseAndReset();
        return 1;
    }
    if (data_02128014.b19 != 0) {
        if (Efx_IsHandleSequenceActive(data_02128014.w14) == 0) {
            return 1;
        }
    }
    return 0;
}
