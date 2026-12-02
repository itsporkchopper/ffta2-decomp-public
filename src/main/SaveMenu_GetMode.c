#include "types.h"

typedef struct { s8 a, b, c, mode, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

s32 SaveMenu_GetMode(void)
{
    return gSystemAgbCartridgeCompatibilityFlag.mode;
}
