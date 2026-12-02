#include "types.h"
typedef struct { u8 pad[0x7e]; u8 currentRequestIndex; u8 p3; void *requests[1]; } P;
typedef struct { u32 pad[6]; P *f18; P *f1c; P *f20; } G;
extern G gUiWindows;
extern void UiWindow_SetRequestTextEnabled(void *, u32);
void UiWindow_SetCurrentTextRequestEnabled(u32 enabled)
{
    P *p = gUiWindows.f1c;
    if (p == 0 || p->currentRequestIndex == 0xff) return;
    UiWindow_SetRequestTextEnabled(p->requests[p->currentRequestIndex], enabled);
}
