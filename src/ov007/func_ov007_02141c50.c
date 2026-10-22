#include "types.h"

extern s32 func_ov007_02141c14(void *s, u32 id);
extern void func_ov007_021401dc(void *o, s32 i);
extern u32 func_ov007_02140f18(void *s, s32 i, u32 f);

u32 func_ov007_02141c50(u8 *s, u32 id)
{
    s32 i = func_ov007_02141c14(s, id);
    if (i == -1) return 0;
    func_ov007_021401dc(*(void **)(s + 0x720), i);
    return func_ov007_02140f18(s, i, 1);
}
