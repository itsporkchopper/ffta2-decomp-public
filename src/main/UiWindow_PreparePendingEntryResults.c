#include "types.h"

extern s32 UiWindow_PreparePendingEntryResultFlags(void);

BOOL UiWindow_PreparePendingEntryResults(void)
{
    BOOL r = 0;
    if (UiWindow_PreparePendingEntryResultFlags() != 0) {
        r = 1;
    }
    return r;
}
