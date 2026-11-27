#include "types.h"
extern void UnitActor_SetTextureUploadOnReuseSuppressed(u32 *, u32);
void UnitActorManager_ClearTextureUploadOnReuseSuppression(u8 *p)
{
    u32 *n = *(u32 **)(p + 0x25a0);
    goto cond;
body:
    UnitActor_SetTextureUploadOnReuseSuppressed(n, 0);
    n = (u32 *)n[0];
cond:
    if (n != 0) goto body;
}
