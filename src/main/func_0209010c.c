#include "types.h"
typedef struct { u8 p0[0x78]; u16 f78; } G;
extern G *data_0212eea8;
extern s32 Map_IsLoaded();
BOOL func_0209010c(void)
{
    if (Map_IsLoaded() == 0) return 0;
    return data_0212eea8->f78 != 0;
}
