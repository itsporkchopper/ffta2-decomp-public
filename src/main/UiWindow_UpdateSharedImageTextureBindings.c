#include "types.h"

extern s32 gUiWindowSharedUnitFaceTextWindowsStorage[2][2];
extern s32 gUiWindows[];
extern void UiElements_UpdateImageTextureBindings(s32 p, s32 a);

void UiWindow_UpdateSharedImageTextureBindings(s32 a)
{
    s32 i, j;

    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    if (gUiWindowSharedUnitFaceTextWindowsStorage[i][j] != 0) UiElements_UpdateImageTextureBindings(gUiWindowSharedUnitFaceTextWindowsStorage[i][j] + 0x24, a);
    j++;
c2:
    if (j < 2) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    if (gUiWindows[8] != 0) UiElements_UpdateImageTextureBindings(gUiWindows[8] + 0x24, a);
    if (gUiWindows[6] != 0) UiElements_UpdateImageTextureBindings(gUiWindows[6] + 0x24, a);
}
