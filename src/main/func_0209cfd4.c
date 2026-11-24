#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 fc; } O;
extern s32 func_02091b04(void);
extern u32 AudioStream_GetVolumePercent(void);
extern void func_02020ef0(u32, u32);
s32 func_0209cfd4(O *o, u8 *p)
{
    u32 v;
    if (func_02091b04() == 0) return 0x10;
    if (p[4] == AudioStream_GetVolumePercent()) return 0x10;
    o->f8 = p[2] | (p[3] << 8);
    o->fc = v = p[4];
    func_02020ef0(o->f8, v);
    return 0x27;
}
