#include "types.h"

typedef struct { s8 a, b, operationStatus, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void SaveMenu_SetOperationStatus(s32 operationStatus)
{
    gSystemAgbCartridgeCompatibilityFlag.operationStatus = operationStatus;
}
