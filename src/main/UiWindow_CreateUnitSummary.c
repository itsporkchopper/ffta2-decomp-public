#include "types.h"
typedef struct { u32 pad[2]; u32 f8; } G;
extern G gUiWindows;
extern void UiWindow_HandleUnitSummaryMessage(void);
extern void UiObj_Create(u32, u32, void (*)(void), void *);
void UiWindow_CreateUnitSummary(u32 a, u32 b)
{
    struct { u32 z; u32 a; u32 b; } s;
    if (gUiWindows.f8 != 0) return;
    if (b == 0) return;
    s.a = a;
    s.b = b;
    UiObj_Create(0, 0x1d4, UiWindow_HandleUnitSummaryMessage, &s);
}
