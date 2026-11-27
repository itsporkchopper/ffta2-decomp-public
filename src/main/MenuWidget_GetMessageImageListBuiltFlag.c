#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } data_02131b60;
u32 MenuWidget_GetMessageImageListBuiltFlag(void)
{
    return data_02131b60.f8;
}
