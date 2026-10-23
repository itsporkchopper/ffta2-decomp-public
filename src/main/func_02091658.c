#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 arr[24]; u8 e; } G;
extern G *data_0212eec8;
extern void func_02009594();
void func_02091658(void)
{
    if (data_0212eec8 == 0) return;
    func_02009594(data_0212eec8->arr, 0, 0x18);
}
