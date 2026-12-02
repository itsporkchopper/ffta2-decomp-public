#include "types.h"
typedef struct { u8 pad[0x81]; u8 b81; } O;
extern void UiObj_HideTree(void *treeCursor);
void UiWindow_RequestItemRewardRowHide(O *rowWindow, u8 hideCountdown)
{
    if (rowWindow == 0) return;
    if (hideCountdown != 0) {
        rowWindow->b81 = hideCountdown;
        return;
    }
    UiObj_HideTree(rowWindow);
}
