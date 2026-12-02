#include "types.h"

extern s32 gUiWindowSharedUnitFaceTextWindowsStorage[2][2];
extern void UiTexture_EnsureSharedPixelPool(s32 n);
extern s32 UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void UiWindow_HandleSharedTextureHostMessage(void);
extern void UiWindow_HandleUnitFaceTextMessage(void);
extern void UiWindow_HandlePercentAndValueMessage(void);
extern void UiWindow_HandleAlternatingTextRequestHostMessage(void);
extern void UiWindow_HandleFixedPointValueMessage(void);
extern void UiTextPanel_AcquireGroup(void);

void UiWindow_CreateSharedWindows(void)
{
    struct { s32 a; s32 b; s32 c; } t;
    s32 i, j;

    UiTexture_EnsureSharedPixelPool(2);
    UiObj_Create(0, 0x94, UiWindow_HandleSharedTextureHostMessage, 0);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    if (gUiWindowSharedUnitFaceTextWindowsStorage[i][j] == 0) {
        t.b = i;
        gUiWindowSharedUnitFaceTextWindowsStorage[i][j] = UiObj_Create(0, 0xa4, UiWindow_HandleUnitFaceTextMessage, &t);
    }
    j++;
c2:
    if (j < 2) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    UiObj_Create(0, 0x84, UiWindow_HandlePercentAndValueMessage, 0);
    UiObj_Create(0, 0x88, UiWindow_HandleAlternatingTextRequestHostMessage, 0);
    UiObj_Create(0, 0x80, UiWindow_HandleFixedPointValueMessage, 0);
    UiTextPanel_AcquireGroup();
}
