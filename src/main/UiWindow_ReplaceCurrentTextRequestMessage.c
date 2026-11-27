#include "types.h"
typedef struct { u8 pad[0x7e]; u8 idx; u8 p3; void *h[1]; } P;
typedef struct { u32 pad[6]; P *f18; P *f1c; P *f20; } G;
extern G gUiWindows;
extern void UiWindow_ReplaceTextRequestMessage(void *, u32);
void UiWindow_ReplaceCurrentTextRequestMessage(u32 a)
{
    P *p = gUiWindows.f1c;
    if (p == 0 || p->idx == 0xff) return;
    UiWindow_ReplaceTextRequestMessage(p->h[p->idx], a);
}
