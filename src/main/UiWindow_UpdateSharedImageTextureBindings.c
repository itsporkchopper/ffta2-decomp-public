#include "types.h"

extern s32 gUiWindowSharedUnitFaceTextWindowsStorage[2][2];
extern s32 gUiWindows[];
extern void UiElements_UpdateImageTextureBindings(s32 storage, s32 enabled);

void UiWindow_UpdateSharedImageTextureBindings(s32 enabled)
{
    s32 windowIndex, j;

    windowIndex = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    if (gUiWindowSharedUnitFaceTextWindowsStorage[windowIndex][j] != 0) UiElements_UpdateImageTextureBindings(gUiWindowSharedUnitFaceTextWindowsStorage[windowIndex][j] + 0x24, enabled);
    j++;
c2:
    if (j < 2) goto b2;
    windowIndex++;
c1:
    if (windowIndex < 2) goto b1;
    if (gUiWindows[8] != 0) UiElements_UpdateImageTextureBindings(gUiWindows[8] + 0x24, enabled);
    if (gUiWindows[6] != 0) UiElements_UpdateImageTextureBindings(gUiWindows[6] + 0x24, enabled);
}
