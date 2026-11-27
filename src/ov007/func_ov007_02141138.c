#include "types.h"

extern BOOL UiWindow_IsRequestComplete(void);
extern void UiWindow_DestroyRequest(u32 a);

void func_ov007_02141138(u8 *p)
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
