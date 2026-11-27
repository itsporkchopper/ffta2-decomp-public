#include "types.h"

extern void MenuGraphics_UpdateSubDisplayTransitionState(void);

void ClanPub_UpdateSubDisplayTransitionStateTask(void)
{
    MenuGraphics_UpdateSubDisplayTransitionState();
}
