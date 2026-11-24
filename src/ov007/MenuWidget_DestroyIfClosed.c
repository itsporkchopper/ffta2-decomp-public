#include "types.h"
extern s32 MenuWidget_IsClosed(void *o);
extern void MenuWidget_Destroy(void *o);
void *MenuWidget_DestroyIfClosed(void *o)
{
    if (o == 0) return 0;
    if (MenuWidget_IsClosed(o) == 0) return o;
    MenuWidget_Destroy(o);
    return 0;
}
