#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G data_021325e4;

s32 System_GetAgbCartridgeCompatibilityFlag(void)
{
    return data_021325e4.a;
}
