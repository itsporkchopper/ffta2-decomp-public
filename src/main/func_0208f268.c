#include "types.h"
extern u16 *data_0212eea8;
extern s32 Map_IsInitialized(void);
BOOL func_0208f268(void)
{
    if (Map_IsInitialized() == 0) return 1;
    return *data_0212eea8 == 2;
}
