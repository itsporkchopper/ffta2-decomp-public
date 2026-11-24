#include "types.h"
typedef struct { u8 pad[0x1c0]; u8 displayState; u8 b1c1; } O;
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; O *quantitySelector; u8 pollCount; } data_02132410;
s32 ItemMenu_PollQuantitySelectorOpen(void)
{
    if (++data_02132410.pollCount > 1 && data_02132410.quantitySelector->displayState == 1) {
        return 1;
    }
    return 0;
}
