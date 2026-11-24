#include "types.h"

typedef struct {
    u8 pad[0x140];
    s32 w140;
} G;

extern G *gTitle;

void func_ov010_02134a18(void)
{
    gTitle->w140++;
    if (gTitle->w140 >= 0x1824) {
        gTitle->w140 = 0x1824;
    }
}
