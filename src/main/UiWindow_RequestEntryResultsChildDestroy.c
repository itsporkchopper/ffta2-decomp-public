#include "types.h"
typedef struct { u8 p[0x7c]; u8 f7c; } O;
extern void UiObj_RequestDestroy(O *);
void UiWindow_RequestEntryResultsChildDestroy(O *messageChildAddress)
{
    if (messageChildAddress == 0) return;
    if (messageChildAddress->f7c != 4) return;
    messageChildAddress->f7c = 5;
    UiObj_RequestDestroy(messageChildAddress);
}
