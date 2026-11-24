#include "types.h"
extern s32 *data_0212eea8;
extern s32 Map_IsInitialized(void);
BOOL func_0208afdc(void)
{
    if (data_0212eea8 == 0) return 0;
    if (Map_IsInitialized() == 0) return 1;
    return 0;
}
