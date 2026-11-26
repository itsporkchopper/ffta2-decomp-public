#include "types.h"

extern s32 MenuWidget_GetGridObjectCloseFlag(void *p);
extern void MenuWidget_DestroyGridObjectIfPresent(void *p);

u32 func_ov007_02141e5c(void *p)
{
    if (p == 0) return 0;
    if (MenuWidget_GetGridObjectCloseFlag(p) == 0) return (u32)p;
    MenuWidget_DestroyGridObjectIfPresent(p);
    return 0;
}
