#include "types.h"

typedef struct { s8 a, b, c, d, extraSceneSaveConfirmationFlag; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

void SaveMenu_SetExtraSceneSaveConfirmationFlag(s32 extraSceneSaveConfirmationFlag)
{
    gSystemAgbCartridgeCompatibilityFlag.extraSceneSaveConfirmationFlag = extraSceneSaveConfirmationFlag;
}
