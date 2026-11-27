#include "types.h"
extern void func_020261f4(u32, u32, u32);
s32 EventScript_OpAppendEffectAttachmentTile(void *o, u8 *p)
{
    func_020261f4(p[2], p[3] & 0xf, (p[3] >> 4) & 0xf);
    return 0x10;
}
