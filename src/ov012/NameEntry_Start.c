#include "types.h"

extern u32 gNameEntryWindow;
extern void UiObj_Create(u32, u32, void *, void *);
extern void NameEntry_HandleWindowMessage(void);

void NameEntry_Start(u32 a)
{
    u32 args[3];
    if (gNameEntryWindow != 0) return;
    args[1] = a;
    UiObj_Create(0, 0x204, NameEntry_HandleWindowMessage, args);
}
