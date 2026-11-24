#include "types.h"
typedef struct { u8 pad[0x478]; u32 f478; u8 pad2[0x1d]; u8 f499; } G;
extern G *gEventScriptManagerControl;
u8 func_0209171c(void)
{
    if (gEventScriptManagerControl != 0) return gEventScriptManagerControl->f499;
    return 0;
}
