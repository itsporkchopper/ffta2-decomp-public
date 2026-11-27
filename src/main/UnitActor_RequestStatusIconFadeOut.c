#include "types.h"
typedef struct { u8 pad[0x1b0]; u8 b1b0; } G;
extern G gUnitActorFirstStatusIconEntryActive;
void UnitActor_RequestStatusIconFadeOut(void)
{
    gUnitActorFirstStatusIconEntryActive.b1b0 = 1;
}
