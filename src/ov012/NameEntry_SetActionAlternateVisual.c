#include "types.h"

extern void NameEntry_UpdateActionVisuals(u8 *);

void NameEntry_SetActionAlternateVisual(u8 *actions, u32 actionIndex, s32 useAlternateVisual)
{
    if (actions == 0) return;
    if (useAlternateVisual != 0) {
        *(u32 *)(actions + 0x8c) |= 1 << actionIndex;
    } else {
        *(u32 *)(actions + 0x8c) &= ~(1 << actionIndex);
    }
    NameEntry_UpdateActionVisuals(actions);
}
