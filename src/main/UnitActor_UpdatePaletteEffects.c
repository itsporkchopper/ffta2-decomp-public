#include "types.h"
#pragma opt_propagation off

extern void Palette_PulseTint(u32 a, u32 b, u32 c, u32 d);
extern void UnitActor_BindPaletteOverride(void *o);
extern void UnitActor_ResetPaletteBuffer(void *o, u32 b, u32 x);
extern void UnitActor_UpdatePaletteOverride(void *o);
extern void func_020489bc(u32 a, u32 b, u32 c, u32 d);
extern void func_020489dc(u32 a, u32 b, u32 c, u32 d);
extern void func_020489fc(u32 a, u32 b, u32 c, u32 d);
extern void func_02048a1c(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuCopy8(u32 a, u32 b, u32 c);

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u16 da;
    u8 pad2[0xe4 - 0xdc];
    u32 e4;
    u32 e8;
    u16 ec;
} O;

void UnitActor_UpdatePaletteEffects(O *o, u32 x)
{
    u32 a;
    u32 b;
    u32 t;
    u32 e;
    u32 d;
    a = o->e4;
    b = x;
    if (a == 0 || (b = o->e8) == 0) return;
    if (o->da & 0x80) {
        t = (u16)((s32)o->ec >> 1);
        if (t != 0) {
            Palette_PulseTint(a, b, t, 0x7fff);
            UnitActor_BindPaletteOverride(o);
            o->da &= ~0x200;
        }
    } else if (!(o->da & 0x200)) {
        e = o->ec;
        d = o->d8;
        t = (e << 15) >> 16;
        switch (d) {
        case 1:
            if (t == 0) break;
            UnitActor_ResetPaletteBuffer(o, b, x);
            UnitActor_UpdatePaletteOverride(o);
            o->da |= 0x200;
            break;
        case 2:
            if (t == 0) break;
            func_020489bc(a, b, x, t);
            UnitActor_UpdatePaletteOverride(o);
            break;
        case 3:
            if (t == 0) break;
            func_020489dc(a, b, x, t);
            UnitActor_UpdatePaletteOverride(o);
            break;
        case 4:
            if (t == 0) break;
            func_020489fc(a, b, x, t);
            UnitActor_UpdatePaletteOverride(o);
            break;
        case 5:
            if (t == 0) break;
            func_02048a1c(a, b, x, t);
            UnitActor_UpdatePaletteOverride(o);
            break;
        default:
            MI_CpuCopy8(b, a, e);
            UnitActor_UpdatePaletteOverride(o);
            o->da |= 0x200;
            break;
        }
    }
    o->da &= ~0x2000;
}
