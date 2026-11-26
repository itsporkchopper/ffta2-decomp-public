#include "types.h"

typedef struct { u8 pad[0x12]; s8 a; u8 pad2[0x39]; u8 b; } G;
extern G data_ov008_02139b60;
extern s32 data_ov008_02139b78[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void Shop_ResetSubDisplayPreviewState(void)
{
    s32 i;
    MI_CpuFill8(&data_ov008_02139b60, 0, 0x50);
    i = 0;
    goto cond;
body:
    data_ov008_02139b78[i] = -1;
    i++;
cond:
    if (i < 7) goto body;
    data_ov008_02139b60.a = -1;
    data_ov008_02139b60.b = 11;
}
