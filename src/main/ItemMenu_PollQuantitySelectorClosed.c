#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *f18; u8 b1c; } data_02132410;
s32 ItemMenu_PollQuantitySelectorClosed(void)
{
    if (++data_02132410.b1c > 1 && data_02132410.f18 == 0) {
        return 1;
    }
    return 0;
}
