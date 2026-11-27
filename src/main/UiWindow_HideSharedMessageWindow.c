#include "types.h"

extern void *UiWindow_FindActiveSharedMessageWindow(void);
extern void func_020de188(void *p, s32 a);

void UiWindow_HideSharedMessageWindow(void)
{
    void *p = UiWindow_FindActiveSharedMessageWindow();

    if (p == 0) return;
    func_020de188(p, 0);
}
