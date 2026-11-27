#include "types.h"
typedef struct { s32 f[8]; } G;
extern G gEventResources;
s32 EventScript_GetIndexedProgramData(void)
{
    return gEventResources.f[3];
}
