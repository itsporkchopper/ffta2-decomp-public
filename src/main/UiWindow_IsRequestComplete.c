#include "types.h"

BOOL UiWindow_IsRequestComplete(u8 *o)
{
    if (o == 0) return 1;
    return o[0xa3] == 0x80;
}
