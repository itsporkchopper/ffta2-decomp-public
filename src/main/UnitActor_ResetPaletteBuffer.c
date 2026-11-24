#include "types.h"
extern void Palette_Desaturate(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u8 pad2[0xe4 - 0xda];
    u32 e4;
    u32 e8;
    u16 ec;
} O;
void UnitActor_ResetPaletteBuffer(O *o)
{
    u32 t = (u16)(o->ec >> 1);
    if (o->d8 == 1) {
        Palette_Desaturate(o->e4, o->e8, 0x1f, t);
        return;
    }
    MI_CpuCopy8(o->e8, o->e4, o->ec);
}
