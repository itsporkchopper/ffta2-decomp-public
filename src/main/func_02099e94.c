#include "types.h"
extern struct { u32 pad[4]; void *p; } data_0212eff8;
extern void UiTexture_ReleaseIfPresent(void *p);
void func_02099e94(void)
{
    if (data_0212eff8.p == 0) return;
    UiTexture_ReleaseIfPresent(data_0212eff8.p);
    data_0212eff8.p = 0;
}
