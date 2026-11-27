#include "types.h"
typedef struct { u8 a, b, c, d, e; } Q;
extern Q data_021319b4;
void MenuGraphics_ClearEntryResultCounterChangesPending(void)
{
    data_021319b4.e = 0;
}
