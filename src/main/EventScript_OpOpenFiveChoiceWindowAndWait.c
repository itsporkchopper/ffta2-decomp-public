#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void UiWindow_CreateFiveChoiceWindowIfAbsent(u32 a);
extern void UiWindow_IsFiveChoiceWindowAbsent(void);
s32 EventScript_OpOpenFiveChoiceWindowAndWait(S *s, u8 *a) {
    UiWindow_CreateFiveChoiceWindowIfAbsent(a[2]);
    s->f1c = UiWindow_IsFiveChoiceWindowAbsent;
    return 0x15;
}
