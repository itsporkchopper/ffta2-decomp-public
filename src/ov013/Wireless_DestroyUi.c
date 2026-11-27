#include "types.h"

typedef struct { u32 a; u32 b; } G;
extern G *gWirelessUi;
extern u32 gUiWindowSharedHelpLayoutResource;
extern void UiObj_RequestDestroy(void);
extern s32 UiObj_TestRegistryAbsence(u32 a);
extern void UiTextPanel_ReleaseGroup(void);
extern void UiResource_FreeLoadedData(u32 a);
extern void Mem_Free(void *a);

void Wireless_DestroyUi(u32 *a)
{
    if (gWirelessUi->b != 0) {
        u32 q;
        UiObj_RequestDestroy();
        q = gWirelessUi->b;
        for (;;) {
            if (UiObj_TestRegistryAbsence(q) != 0) break;
            ((void (*)(s32))a[3])(1);
        }
        gWirelessUi->b = 0;
    }
    UiTextPanel_ReleaseGroup();
    UiResource_FreeLoadedData(gWirelessUi->a);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    Mem_Free(gWirelessUi);
    gWirelessUi = 0;
}
