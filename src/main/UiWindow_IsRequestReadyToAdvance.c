#include "types.h"

BOOL UiWindow_IsRequestReadyToAdvance(u8 *o)
{
    if (o == 0) return 0;
    return o[0xa3] == 2;
}
