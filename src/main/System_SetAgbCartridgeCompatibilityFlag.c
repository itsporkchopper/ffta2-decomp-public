#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void System_SetAgbCartridgeCompatibilityFlag(s32 agbCartridgeCompatibilityFlag)
{
    gSystemAgbCartridgeCompatibilityFlag.a = agbCartridgeCompatibilityFlag;
}
