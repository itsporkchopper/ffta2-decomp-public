#include "types.h"
typedef struct { s32 f[8]; } G;
extern G gEventResources;
s32 func_02093bfc(void)
{
    return gEventResources.f[3];
}
