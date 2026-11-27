#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void UiWindow_CreateFiveChoiceWindowIfAbsent(u32 a);
extern void func_020dfb68(void);
s32 EventScript_OpOpenFiveChoiceWindowAndWait(S *s, u8 *a) {
    UiWindow_CreateFiveChoiceWindowIfAbsent(a[2]);
    s->f1c = func_020dfb68;
    return 0x15;
}
