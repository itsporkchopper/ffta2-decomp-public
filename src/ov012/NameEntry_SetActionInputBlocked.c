#include "types.h"

typedef struct NameEntryActionInputAccess {
    u8 pad[0x90];
    u32 inputBlocked : 1;
    u32 fpad : 31;
} NameEntryActionInputAccess;

extern void NameEntry_UpdateActionVisuals(NameEntryActionInputAccess *);

void NameEntry_SetActionInputBlocked(NameEntryActionInputAccess *actions, u32 blocked)
{
    if (actions != 0) actions->inputBlocked = blocked;
    NameEntry_UpdateActionVisuals(actions);
}
