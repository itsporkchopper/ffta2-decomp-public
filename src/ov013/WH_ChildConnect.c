#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void DC_FlushRange(void *a, u32 b);
extern void DC_WaitWriteBufferEmpty(void);
extern s32 func_ov013_02135198(void);
extern u32 data_ov013_0213e560;
extern u32 data_ov013_0213e564;
extern u32 gWirelessConnectMode;
extern u8 data_ov013_0213e4a0[];

s32 func_ov013_02135bac(u32 a, void *b)
{
    data_ov013_0213e560 = 0xc0;
    data_ov013_0213e564 = 0x20;
    gWirelessConnectMode = a;
    WH_ChangeSysState(3);
    switch (a) {
    case 1:
    case 3:
    case 5:
        MI_CpuCopy8(b, data_ov013_0213e4a0, 0xc0);
        DC_FlushRange(data_ov013_0213e4a0, 0xc0);
        DC_WaitWriteBufferEmpty();
        return func_ov013_02135198();
    }
    return 0;
}
