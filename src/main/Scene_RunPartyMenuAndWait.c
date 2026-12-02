#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern void PartyMenu_StartOverlayTaskIfAbsent(u32 initialSelectedUnit, u32 openUnitMenu);
extern s32 PartyMenu_IsMenuTaskAbsent(void);

s32 Scene_RunPartyMenuAndWait(T *t)
{
    PartyMenu_StartOverlayTaskIfAbsent(0, 0);
    for (;;) {
        if (PartyMenu_IsMenuTaskAbsent() != 0) break;
        t->f0c(1);
    }
    return 0;
}
