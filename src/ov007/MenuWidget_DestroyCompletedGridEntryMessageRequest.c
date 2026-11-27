#include "types.h"

extern BOOL UiWindow_IsRequestComplete(void);
extern void UiWindow_DestroyRequest(u32 a);

void MenuWidget_DestroyCompletedGridEntryMessageRequest(u8 *p)
{
    if (*(u32 *)(p + 0x728) == 0) {
        return;
    }
    if (UiWindow_IsRequestComplete() == 0) {
        return;
    }
    UiWindow_DestroyRequest(*(u32 *)(p + 0x728));
    *(u32 *)(p + 0x728) = 0;
}
