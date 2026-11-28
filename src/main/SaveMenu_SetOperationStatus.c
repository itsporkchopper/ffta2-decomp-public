#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void SaveMenu_SetOperationStatus(s32 operationStatus)
{
    gSystemAgbCartridgeCompatibilityFlag.c = operationStatus;
}
