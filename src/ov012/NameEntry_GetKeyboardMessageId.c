#include "types.h"

typedef struct { u16 h[8]; } E;
extern E data_ov012_02137496[];

u16 NameEntry_GetKeyboardMessageId(u8 *o, s32 x, s32 y)
{
    s32 idx;
    if (x < 0 || x >= o[0x87]) return 0xffff;
    if (y < 0 || y >= o[0x88]) return 0xffff;
    idx = o[0x88] * x + y;
    return idx + data_ov012_02137496[o[0x85]].h[o[0x86]];
}
