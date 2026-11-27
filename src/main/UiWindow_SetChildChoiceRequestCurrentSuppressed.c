#include "types.h"

typedef struct { u8 pad[0x8c]; s32 f8c; } Q;
typedef struct { s32 f0; Q *f4; } G;
extern G gUiWindows;
extern void UiWindow_SetRequestObjectCurrent(s32, s32);

void UiWindow_SetChildChoiceRequestCurrentSuppressed(s32 a)
{
    Q *q = gUiWindows.f4;
    s32 v;
    if (q == 0 || (v = q->f8c) == 0) return;
    UiWindow_SetRequestObjectCurrent(v, a == 0);
}
