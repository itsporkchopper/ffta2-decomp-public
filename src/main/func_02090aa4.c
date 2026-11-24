#include "types.h"
typedef struct { u16 f0; u16 p; u32 p2[2]; u32 f0c; } G;
extern G *data_0212eea8;
extern s32 Map_IsLoaded();
void func_02090aa4(void)
{
    if (Map_IsLoaded() == 0) return;
    if (data_0212eea8->f0 != 0x10) return;
    data_0212eea8->f0c |= 0x100;
    data_0212eea8->f0 = 3;
}
