#include "types.h"

extern s32 Graphics_IsScreenFadeComplete(void);

s32 Graphics_QueryScreenFadeComplete(void)
{
    return Graphics_IsScreenFadeComplete() != 0;
}
