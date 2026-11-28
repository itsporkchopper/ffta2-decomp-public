#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void SaveMenu_SetExtraSceneSaveConfirmationFlag(s32 extraSceneSaveConfirmationFlag)
{
    gSystemAgbCartridgeCompatibilityFlag.e = extraSceneSaveConfirmationFlag;
}
