#include "types.h"

typedef struct G { u8 pad[0x1b2]; u8 flag : 1; } G;
extern G gUnitActorFirstStatusIconEntryActive;

void UnitActor_RequestStatusIconSelectionRebuild(void)
{
    gUnitActorFirstStatusIconEntryActive.flag = 1;
}
