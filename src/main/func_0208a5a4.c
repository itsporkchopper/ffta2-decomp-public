#include "types.h"

extern s32 Graphics_IsScreenFadeComplete(void);

s32 func_0208a5a4(void)
{
    return Graphics_IsScreenFadeComplete() != 0;
}
