#include "types.h"

extern s32 data_0211c114;
extern void FS_UnloadOverlay(u32 a);

void func_02041e10(void)
{
    if (data_0211c114 == -1) {
        return;
    }
    FS_UnloadOverlay(0);
    data_0211c114 = -1;
}
