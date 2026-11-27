#include "types.h"

extern s32 data_02131690[2][2];
extern void UiTexture_EnsureSharedPixelPool(s32 n);
extern s32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleSharedTextureHostMessage(void);
extern void UiWindow_HandleUnitFaceTextMessage(void);
extern void func_020de1e4(void);
extern void func_020de3a4(void);
extern void func_020de4e8(void);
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
    if (data_02131690[i][j] == 0) {
        t.b = i;
        data_02131690[i][j] = UiObj_Create(0, 0xa4, UiWindow_HandleUnitFaceTextMessage, &t);
    }
    j++;
c2:
    if (j < 2) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    UiObj_Create(0, 0x84, func_020de1e4, 0);
    UiObj_Create(0, 0x88, func_020de3a4, 0);
    UiObj_Create(0, 0x80, func_020de4e8, 0);
    UiTextPanel_AcquireGroup();
}
