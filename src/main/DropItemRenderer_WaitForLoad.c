#include "types.h"
typedef struct { u8 pad[0xc]; void (*wait)(s32); } W;
extern BOOL DropItemRenderer_IsLoadFinished(void *o);
void DropItemRenderer_WaitForLoad(void *o, W *w)
{
    s32 one = 1;
    for (;;) {
        if (DropItemRenderer_IsLoadFinished(o) != 0) return;
        w->wait(one);
    }
}
