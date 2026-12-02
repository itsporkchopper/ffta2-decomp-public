#include "types.h"

typedef struct { u8 pad[0x8c]; s32 requestObject; } ChildRequestSequenceWindowView;
typedef struct { s32 f0; ChildRequestSequenceWindowView *childRequestSequenceWindow; } G;
extern G gUiWindows;
extern void UiWindow_SetRequestObjectCurrent(s32, s32);

void UiWindow_SetChildChoiceRequestCurrentSuppressed(s32 suppressed)
{
    ChildRequestSequenceWindowView *q = gUiWindows.childRequestSequenceWindow;
    s32 v;
    if (q == 0 || (v = q->requestObject) == 0) return;
    UiWindow_SetRequestObjectCurrent(v, suppressed == 0);
}
