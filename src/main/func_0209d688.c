#include "types.h"
extern const u32 gEventScriptOpcodeTable[][2];
extern void func_02095064(u32);
s32 func_0209d688(u32 *o, u8 *p)
{
    u32 t = gEventScriptOpcodeTable[p[0] | (p[1] << 8)][0];
    u32 w = p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24);
    func_02095064((w + t) + (o[5] + o[4]));
    return 0x10;
}
