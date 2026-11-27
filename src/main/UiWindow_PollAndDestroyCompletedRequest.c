#include "types.h"

extern BOOL UiWindow_IsRequestComplete(u8 *o);
extern void UiWindow_DestroyRequest(u8 *o);

u8 *UiWindow_PollAndDestroyCompletedRequest(u8 *o)
{
    if (o == 0) return 0;
    if (UiWindow_IsRequestComplete(o) == 0) return o;
    UiWindow_DestroyRequest(o);
    return 0;
}
