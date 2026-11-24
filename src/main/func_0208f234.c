#include "types.h"
extern u16 *data_0212eea8;
extern s32 Map_IsInitialized(void);
extern s32 Map_IsLoaded(void);
void func_0208f234(void)
{
    if (Map_IsInitialized() == 0) return;
    if (Map_IsLoaded() == 0) return;
    *data_0212eea8 = 0x11;
}
