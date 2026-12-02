#include "types.h"

BOOL UiWindow_IsRequestReadyToAdvance(u8 *requestAddress)
{
    if (requestAddress == 0) return 0;
    return requestAddress[0xa3] == 2;
}
