#include "types.h"
typedef struct { u8 a, b, c, d, e; } Q;
extern Q gMenuGraphicsEntryResultCounterChangeBytes;
void MenuGraphics_ClearEntryResultCounterChangesPending(void)
{
    gMenuGraphicsEntryResultCounterChangeBytes.e = 0;
}
