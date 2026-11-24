#include "types.h"
typedef struct { u16 a, b; } Pt;
void UnitActor_GetEffectiveRenderPosition(u8 *o, u8 *out)
{
    u8 *p = *(u8 **)(o + 0x70);
    if (p != 0) {
        *(Pt *)out = *(Pt *)(p + 0x20);
        *(u16 *)(out + 4) = *(u16 *)(p + 0x24);
        return;
    }
    *(Pt *)out = *(Pt *)(o + 0x3c);
    *(u16 *)(out + 4) = *(u16 *)(o + 0x40);
}
