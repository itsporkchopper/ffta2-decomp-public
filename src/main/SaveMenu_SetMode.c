#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void SaveMenu_SetMode(s32 mode)
{
    gSystemAgbCartridgeCompatibilityFlag.d = mode;
}
