#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 arr[24]; u8 e; } G;
extern G *data_0212eec8;
u8 func_0209163c(void)
{
    if (data_0212eec8 != 0) return data_0212eec8->c;
    return 0;
}
