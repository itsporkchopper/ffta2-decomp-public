#include "types.h"
extern void SpriteFrame_FreeRuntime(void);
void SpriteFrame_FreeRuntimeAndClear(s32 *p)
{
    if (*p == 0) {
        return;
    }
    SpriteFrame_FreeRuntime();
    *p = 0;
}
