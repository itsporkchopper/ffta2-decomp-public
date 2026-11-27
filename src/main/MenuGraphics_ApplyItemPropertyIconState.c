#include "types.h"
typedef struct { u8 a, b, c, d; } T4;
extern T4 gMenuGraphicsItemPropertyIconPriorities;
extern u8 gMenuGraphicsUnitPropertyIconStates[];
void MenuGraphics_ApplyItemPropertyIconState(u8 *o)
{
    s32 v = o[0x12] - 1;
    u8 val;
    u8 n = v / 5 + 1;
    u8 idx = v % 5;
    T4 t = gMenuGraphicsItemPropertyIconPriorities;
    if (idx == 4) return;
    val = *(u8 *)(idx + (u32)&t);
    if (gMenuGraphicsUnitPropertyIconStates[n] >= val) {
        if (gMenuGraphicsUnitPropertyIconStates[n] != 1 || val != 0) return;
    }
    gMenuGraphicsUnitPropertyIconStates[n] = val;
}
