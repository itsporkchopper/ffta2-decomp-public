#include "types.h"
extern void SpriteFrame_FreeRuntime(void);
void func_02047f38(s32 *p)
{
    if (*p == 0) {
        return;
    }
    SpriteFrame_FreeRuntime();
    *p = 0;
}
