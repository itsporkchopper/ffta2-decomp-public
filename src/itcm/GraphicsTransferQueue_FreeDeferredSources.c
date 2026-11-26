#include "types.h"
typedef struct {
    u8 pad[0x1010];
    u32 arr[0x80];
    u16 count;
} G;
extern G *gGraphicsTransferState;
extern void Mem_FreeAny(u32 a);
void GraphicsTransferQueue_FreeDeferredSources(void)
{
    s32 i;
    G *p;
    if (gGraphicsTransferState == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    Mem_FreeAny(p->arr[i]);
    i++;
cond:
    p = gGraphicsTransferState;
    if (i < p->count) goto body;
    p->count = 0;
}
