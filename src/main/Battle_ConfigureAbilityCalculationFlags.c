#include "types.h"
typedef struct { u8 pad[0xc4b0]; u16 f; } G;
extern s32 Unit_PassesFixedResourceCostOverrideGate(s32);
extern s32 Unit_UsesAlternateAbilityCostResource(s32);
void Battle_ConfigureAbilityCalculationFlags(G *g, s32 a, s32 b, s32 c, s32 d, u16 e)
{
    g->f &= ~0x3c;
    if (Unit_PassesFixedResourceCostOverrideGate(a) != 0) {
        if (e == 0x31f && b == 0 && c == 0 && d == 0) g->f |= 4;
    }
    if (Unit_UsesAlternateAbilityCostResource(a) != 0) g->f |= 8;
    if (b != 0) g->f |= 0x10;
    if (c != 0) g->f |= 0x20;
}
