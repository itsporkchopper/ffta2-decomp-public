#include "types.h"
extern u16 *data_0212eea8;
extern s32 Map_IsInitialized(void);
BOOL Map_IsLoaded(void)
{
    if (Map_IsInitialized() == 0) return 0;
    return *data_0212eea8 == 0x10;
}
