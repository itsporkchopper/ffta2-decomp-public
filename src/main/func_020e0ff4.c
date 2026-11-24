#include "types.h"
typedef struct { u32 pad[2]; u32 f8; } G;
extern G gUiWindows;
u32 func_020e0ff4(void)
{
    return gUiWindows.f8 == 0;
}
