#include "types.h"

typedef struct { u8 pad[8]; u32 f8; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

u32 SaveMenu_GetWorkBuffer(void)
{
    return gSystemAgbCartridgeCompatibilityFlag.f8;
}
