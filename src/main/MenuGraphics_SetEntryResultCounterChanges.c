#include "types.h"
typedef struct { u8 a, b, c, d; } P4;
typedef struct { P4 p; u8 e; } Q;
extern Q data_021319b4;
void MenuGraphics_SetEntryResultCounterChanges(P4 *p)
{
    data_021319b4.e = 1;
    data_021319b4.p = *p;
}
