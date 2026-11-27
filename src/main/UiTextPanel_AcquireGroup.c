#include "types.h"
typedef struct { u8 pad[0x88]; s32 cnt; } P;
typedef struct { u32 pad[5]; P *f14; } G;
extern G gUiWindows;
extern void UiTextPanel_HandleGroupMessage(void);
extern void UiObj_Create(u32, u32, void (*)(void), u32);
void UiTextPanel_AcquireGroup(void)
{
    P *p = gUiWindows.f14;
    if (p != 0) {
        p->cnt++;
        return;
    }
    UiObj_Create(0, 0xa4, UiTextPanel_HandleGroupMessage, 0);
}
