#include "types.h"

extern s32 gUiWindows[];
extern char data_02131688[];
extern void UiWindow_HandleMessageIndexSelectionMessage(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void UiWindow_CreateMessageIndexSelectionWindowIfAbsent(char *s)
{
    struct { s32 a; char *b; s32 c; } t;

    if (gUiWindows[14] != 0) return;
    if (s == 0) s = data_02131688;
    t.b = s;
    UiObj_Create(0, 0xe0, UiWindow_HandleMessageIndexSelectionMessage, &t);
}
