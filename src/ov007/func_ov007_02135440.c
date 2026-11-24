#include "types.h"

extern u8 *data_ov007_02142960;
extern void func_ov007_02135158(void);
extern void UiObj_Create(u32 a, u32 b, void *fn, void *args);

void func_ov007_02135440(u32 a, u32 b)
{
    u32 args[3];
    if (data_ov007_02142960 != 0) {
        return;
    }
    args[1] = a;
    args[2] = b;
    UiObj_Create(0, 0x2e0, func_ov007_02135158, args);
}
