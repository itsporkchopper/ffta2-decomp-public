#include "types.h"
typedef struct { u8 pad[0xc]; void (*wait)(s32); } W;
extern BOOL DropItemRenderer_IsLoadFinished(void *renderer);
void DropItemRenderer_WaitForLoad(void *renderer, W *waitContext)
{
    s32 one = 1;
    for (;;) {
        if (DropItemRenderer_IsLoadFinished(renderer) != 0) return;
        waitContext->wait(one);
    }
}
