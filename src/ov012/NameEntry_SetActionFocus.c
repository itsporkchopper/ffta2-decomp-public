#include "types.h"

extern void NameEntry_UpdateActionVisuals(u8 *);

void NameEntry_SetActionFocus(u8 *actions, s32 actionIndex)
{
    if (actionIndex >= 2) return;
    *(s32 *)(actions + 0x88) = actionIndex;
    NameEntry_UpdateActionVisuals(actions);
}
