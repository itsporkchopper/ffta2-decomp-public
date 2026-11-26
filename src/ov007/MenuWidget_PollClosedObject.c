#include "types.h"

extern s32 MenuWidget_IsClosed(void *a);
extern void UiObj_Destroy(void *a);

void *MenuWidget_PollClosedObject(void *a)
{
    if (a == 0) {
        return 0;
    }
    if (MenuWidget_IsClosed(a) == 0) {
        return a;
    }
    UiObj_Destroy(a);
    return 0;
}
