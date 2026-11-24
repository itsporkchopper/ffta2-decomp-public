#include "types.h"
typedef struct { u8 pad[0x478]; u32 f478; u8 pad2[0x1d]; u8 f499; } G;
extern G *gEventScriptManagerControl;
u32 func_02091750(void)
{
    if (gEventScriptManagerControl != 0) return gEventScriptManagerControl->f478;
    return 0;
}
