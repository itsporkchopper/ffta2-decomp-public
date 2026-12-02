#include "types.h"

extern s32 gUiWindowSharedUnitFaceTextWindowsStorage[2][2];
extern s32 gUiWindows[];
extern void UiTexture_ReleaseSharedPixelPool(void);
extern void UiObj_Destroy(s32 object);
extern void UiTextPanel_ReleaseGroup(void);

void UiWindow_ReleaseSharedWindows(void)
{
    s32 i, j, z;

    UiTexture_ReleaseSharedPixelPool();
    i = z = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    if (gUiWindowSharedUnitFaceTextWindowsStorage[i][j] != 0) {
        UiObj_Destroy(gUiWindowSharedUnitFaceTextWindowsStorage[i][j]);
        gUiWindowSharedUnitFaceTextWindowsStorage[i][j] = z;
    }
    j++;
c2:
    if (j < 2) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    if (gUiWindows[9] != 0) UiObj_Destroy(gUiWindows[9]);
    if (gUiWindows[8] != 0) UiObj_Destroy(gUiWindows[8]);
    if (gUiWindows[7] != 0) UiObj_Destroy(gUiWindows[7]);
    if (gUiWindows[6] != 0) UiObj_Destroy(gUiWindows[6]);
    UiTextPanel_ReleaseGroup();
}
