#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
} data_02128014;
extern struct {
    u8 pad[0x290];
    u8 b290;
} data_02128068;
extern void func_02024f18(void);
extern s32 EfxAudio_IsArchiveReleaseFinished(void);

BOOL func_02025044(void)
{
    if (data_02128014.w10 == 0) {
        return 1;
    }
    data_02128014.w10 = 0;
    func_02024f18();
    if (data_02128068.b290 != 0) {
        return 0;
    }
    if (EfxAudio_IsArchiveReleaseFinished() == 0) {
        return 0;
    }
    data_02128014.w10 = 0;
    return 1;
}
