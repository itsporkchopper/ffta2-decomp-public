#include "types.h"

typedef struct { s8 a, b, c, mode, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void SaveMenu_SetMode(s32 mode)
{
    gSystemAgbCartridgeCompatibilityFlag.mode = mode;
}
