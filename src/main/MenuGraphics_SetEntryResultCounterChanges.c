#include "types.h"
typedef struct { u8 a, b, c, d; } P4;
typedef struct { P4 p; u8 e; } Q;
extern Q gMenuGraphicsEntryResultCounterChangeBytes;
void MenuGraphics_SetEntryResultCounterChanges(P4 *p)
{
    gMenuGraphicsEntryResultCounterChangeBytes.e = 1;
    gMenuGraphicsEntryResultCounterChangeBytes.p = *p;
}
