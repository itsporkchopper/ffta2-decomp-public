#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} data_02128014;
extern struct {
    u8 pad[0x7d];
    s8 b7d;
} data_0211bedc;
extern u32 EfxPool_RequestReleaseThunk(u32);

BOOL EfxPool_PollSharedEfxFadeOut(void)
{
    s8 v;

    if (data_02128014.w8 == 0) {
        return 1;
    }
    if (data_02128014.wc != 0) {
        v = data_0211bedc.b7d - 4;
        if (v <= 0) {
            data_0211bedc.b7d = 0;
            EfxPool_RequestReleaseThunk(data_02128014.w8);
            data_02128014.w8 = 0;
            data_02128014.wc = 0;
            return 1;
        }
        data_0211bedc.b7d = v;
    }
    return 0;
}
