#include "types.h"

typedef struct {
    u16 a;
    u8 cnt;
} C;
extern C data_02126020;
extern u16 func_0201eac8(void);

u32 func_0201ed70(void)
{
    if (func_0201eac8() == 0x30c) {
        if (++data_02126020.cnt >= 10) {
            return 1;
        }
    } else {
        data_02126020.cnt = 0;
    }
    return 0;
}
