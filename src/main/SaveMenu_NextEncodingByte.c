#include "types.h"

typedef struct { u8 a, b; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

u8 SaveMenu_NextEncodingByte(void)
{
    gSystemAgbCartridgeCompatibilityFlag.b = gSystemAgbCartridgeCompatibilityFlag.b * 5 + 1;
    return gSystemAgbCartridgeCompatibilityFlag.b;
}
