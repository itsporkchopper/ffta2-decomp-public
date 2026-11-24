#include "types.h"
typedef struct { u8 pad[0x47c]; u16 f; } G;
extern G *gEventScriptManagerControl;
u32 func_02091304(void)
{
    if (gEventScriptManagerControl != 0) return gEventScriptManagerControl->f;
    return 0;
}
