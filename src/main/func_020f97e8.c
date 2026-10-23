#include "types.h"
typedef struct { u16 h0; u16 p2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G data_02131bb8;
BOOL func_020f97e8(void)
{
    return (data_02131bb8.f14 & 1) != 0;
}
