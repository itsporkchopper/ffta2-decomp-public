#include "types.h"
typedef struct { s32 f[8]; } G;
extern G gEventResources;
s32 EventScript_GetVm(void)
{
    return gEventResources.f[7];
}
