#include "types.h"

typedef struct { s8 agbCartridgeCompatibilityFlag, b, c, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

s32 System_GetAgbCartridgeCompatibilityFlag(void)
{
    return gSystemAgbCartridgeCompatibilityFlag.agbCartridgeCompatibilityFlag;
}
