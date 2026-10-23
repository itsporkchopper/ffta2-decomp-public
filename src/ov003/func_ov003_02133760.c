#include "types.h"

extern u8 *data_ov003_0213f0a0;
extern void func_0204c884(s32);

void func_ov003_02133760(s32 a)
{
    if (*(s16 *)(data_ov003_0213f0a0 + 0x8388) == -1) return;
    func_0204c884(*(s16 *)(data_ov003_0213f0a0 + 0x8388));
    *(s16 *)(data_ov003_0213f0a0 + 0x8388) = -1;
    if (a != 0) {
        *(s16 *)(data_ov003_0213f0a0 + 0x10a) = -1;
    }
}
