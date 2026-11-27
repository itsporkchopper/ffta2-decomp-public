#include "types.h"

void UiWindow_SetLayoutId(u8 *o, u8 v)
{
    o[0x81] = v;
}
