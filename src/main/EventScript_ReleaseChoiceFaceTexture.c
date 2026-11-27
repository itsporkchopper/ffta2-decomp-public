#include "types.h"
extern struct { u32 pad[4]; void *p; } data_0212eff8;
extern void UiTexture_ReleaseIfPresent(void *p);
void EventScript_ReleaseChoiceFaceTexture(void)
{
    if (data_0212eff8.p == 0) return;
    UiTexture_ReleaseIfPresent(data_0212eff8.p);
    data_0212eff8.p = 0;
}
