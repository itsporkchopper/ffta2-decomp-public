#include "types.h"

extern void UiObj_Destroy(u8 *object);

void UiWindow_DestroyRequest(u8 *requestAddress)
{
    if (requestAddress == 0) return;
    UiObj_Destroy(requestAddress);
}
