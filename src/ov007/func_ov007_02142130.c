#include "types.h"

extern u32 func_ov007_02141c50(void *s, u32 id);

u32 func_ov007_02142130(u8 *s, u32 id)
{
    if (s == 0) return 0;
    if (s[0x7c] != 10) return 0;
    return func_ov007_02141c50(s, id);
}
