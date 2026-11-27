#include "types.h"
typedef struct { u8 pad[0x88]; s32 cnt; } P;
typedef struct { u32 pad[5]; P *f14; } G;
extern G gUiWindows;
extern void UiObj_Destroy(P *);
void UiTextPanel_ReleaseGroup(void)
{
    P *p = gUiWindows.f14;
    if (p == 0) return;
    if (p->cnt > 0) {
        p->cnt--;
        return;
    }
    UiObj_Destroy(p);
}
