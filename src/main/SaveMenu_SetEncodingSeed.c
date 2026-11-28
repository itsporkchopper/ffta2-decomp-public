#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void SaveMenu_SetEncodingSeed(s32 encodingSeed)
{
    gSystemAgbCartridgeCompatibilityFlag.b = encodingSeed;
}
