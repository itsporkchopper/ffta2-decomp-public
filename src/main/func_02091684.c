#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 arr[24]; u8 e; } G;
extern G *data_0212eec8;
void func_02091684(u32 i, u8 v)
{
    G *g = data_0212eec8;
    if (i >= 0x18) i = 0x17;
    if (g != 0) g->arr[i] = v;
}
