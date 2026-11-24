#include "types.h"
typedef struct { s32 f[8]; } G;
extern G gEventResources;
s32 func_02093c0c(void)
{
    return gEventResources.f[5];
}
