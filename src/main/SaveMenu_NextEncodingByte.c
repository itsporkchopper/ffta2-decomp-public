#include "types.h"

typedef struct { u8 a, encodingSeed; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

u8 SaveMenu_NextEncodingByte(void)
{
    gSystemAgbCartridgeCompatibilityFlag.encodingSeed = gSystemAgbCartridgeCompatibilityFlag.encodingSeed * 5 + 1;
    return gSystemAgbCartridgeCompatibilityFlag.encodingSeed;
}
