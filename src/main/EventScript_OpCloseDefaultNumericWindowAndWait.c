#include "types.h"
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void EventScript_IsDefaultNumericWindowClosed(void);
s32 EventScript_OpCloseDefaultNumericWindowAndWait(u8 *self, u8 *cmd) {
    UiWindow_RequestDefaultNumericWindowClose();
    *(void **)(self + 0x1c) = (void *)EventScript_IsDefaultNumericWindowClosed;
    return 0x15;
}
