#include "types.h"

extern void func_ov007_0213f820(u32 o, s32 idx, s16 *out);
extern void func_ov007_0213e7cc(u32 o, s32 a, s32 b, u32 c);
extern void func_ov007_0213ebe4(u32 o, s32 a, s32 b, u32 c);

void func_ov007_02140eb8(u8 *p, s32 b, u32 c)
{
    s16 t[4];
    if (*(u32 *)(p + 0x720) != 0 && *(u32 *)(p + 0x718) != 0) {
        func_ov007_0213f820(*(u32 *)(p + 0x720), b, t);
        func_ov007_0213e7cc(*(u32 *)(p + 0x718), t[0], t[1], c);
        func_ov007_0213ebe4(*(u32 *)(p + 0x71c), t[0], t[1], c);
    }
}
