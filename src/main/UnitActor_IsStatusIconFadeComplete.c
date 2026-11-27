#include "types.h"

typedef struct G { u8 pad[0x1b0]; u8 f1b0; s8 f1b1; } G;
extern G gUnitActorFirstStatusIconEntryActive;

BOOL UnitActor_IsStatusIconFadeComplete(void)
{
    u32 v = gUnitActorFirstStatusIconEntryActive.f1b0;
    if (v == 1) {
        return gUnitActorFirstStatusIconEntryActive.f1b1 == 1;
    }
    return v != 2;
}
