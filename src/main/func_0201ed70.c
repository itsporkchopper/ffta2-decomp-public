#include "types.h"

typedef struct {
    u16 a;
    u8 cnt;
} C;
extern C data_02126020;
extern u16 Pad_GetHeld(void);

u32 func_0201ed70(void)
{
    if (Pad_GetHeld() == 0x30c) {
        if (++data_02126020.cnt >= 10) {
            return 1;
        }
    } else {
        data_02126020.cnt = 0;
    }
    return 0;
}
