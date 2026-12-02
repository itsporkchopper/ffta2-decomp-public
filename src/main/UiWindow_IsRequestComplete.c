#include "types.h"

BOOL UiWindow_IsRequestComplete(u8 *requestAddress)
{
    if (requestAddress == 0) return 1;
    return requestAddress[0xa3] == 0x80;
}
