#include "types.h"

extern vu16 OSi_IsResetOccurred;
extern void OSi_ReloadRomData(void);
extern void Reset_ClearSharedStateAndJumpToEntry(void);

void OSi_DoResetSystem(void) {
    while (OSi_IsResetOccurred == 0) {
    }
    *(vu16 *)0x4000208 = 0;
    OSi_ReloadRomData();
    Reset_ClearSharedStateAndJumpToEntry();
}
