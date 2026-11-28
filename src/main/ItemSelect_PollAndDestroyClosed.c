#include "types.h"

extern s32 ItemSelect_IsClosed(u32 window);
extern void UiObj_Destroy(u32 object);

u32 ItemSelect_PollAndDestroyClosed(u32 window)
{
    if (window == 0) return 0;
    if (ItemSelect_IsClosed(window) == 0) return window;
    UiObj_Destroy(window);
    return 0;
}
