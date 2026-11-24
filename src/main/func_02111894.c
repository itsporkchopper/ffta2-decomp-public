#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 f9c; } data_02132634;
extern struct { u8 pad[0x18]; u32 f18; } data_02132abc;
extern u8 data_02132b08[];
extern s32 MenuGraphics_FinishResourceLoad(void *p);
extern s32 func_02101f58(void *p);

s32 func_02111894(void)
{
    if (data_02132634.f9c == 0) {
        return 1;
    }
    if (MenuGraphics_FinishResourceLoad(data_02132b08) != 0) {
        if (func_02101f58(&data_02132abc) != 0) {
            data_02132634.fc = data_02132abc.f18;
            data_02132abc.f18 = 0;
            return 1;
        }
    }
    return 0;
}
