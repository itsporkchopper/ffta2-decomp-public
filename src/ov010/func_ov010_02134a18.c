#include "types.h"

typedef struct {
    u8 pad[0x140];
    s32 w140;
} G;

extern G *data_ov010_021357a0;

void func_ov010_02134a18(void)
{
    data_ov010_021357a0->w140++;
    if (data_ov010_021357a0->w140 >= 0x1824) {
        data_ov010_021357a0->w140 = 0x1824;
    }
}
