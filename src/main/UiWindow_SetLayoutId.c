#include "types.h"

void UiWindow_SetLayoutId(u8 *o, u8 layoutId)
{
    o[0x81] = layoutId;
}
