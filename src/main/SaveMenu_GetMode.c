#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

s32 SaveMenu_GetMode(void)
{
    return gSystemAgbCartridgeCompatibilityFlag.d;
}
