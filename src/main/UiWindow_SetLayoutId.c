#include "types.h"

void UiWindow_SetLayoutId(u8 *requestWindow, u8 layoutId)
{
    requestWindow[0x81] = layoutId;
}
