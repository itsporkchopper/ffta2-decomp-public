#include "types.h"
typedef struct { u8 p[0x7c]; u8 f7c; } O;
extern void UiObj_RequestDestroy(O *);
void UiWindow_RequestEntryResultsChildDestroy(O *o)
{
    if (o == 0) return;
    if (o->f7c != 4) return;
    o->f7c = 5;
    UiObj_RequestDestroy(o);
}
