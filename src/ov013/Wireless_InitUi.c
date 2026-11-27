#include "types.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Q;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;
extern Q *gWirelessUi;
extern u8 gWirelessResult;
extern u8 gWirelessResourceName[];
extern u8 gWirelessHelpLayoutName[];
extern u32 gUiWindowSharedHelpLayoutResource;

extern Q *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiDsl_InitLoadDescriptor(void *a);
extern s32 UiDsl_SubmitLoadDescriptor(void *a);
extern u32 UiLayout_Load(void *a, s32 b);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiTextPanel_AcquireGroup(void);
extern s32 UiObj_Create(s32 a, s32 b, void *c, s32 d);
extern void UiObj_SetVisible(s32 a, s32 b);
extern s32 Wireless_HandleUiMessage(void);

void Wireless_InitUi(Self *self)
{
    struct { u32 a; u32 b; u8 c, d, e, f; } sp;
    gWirelessUi = Mem_AllocFromHeap(5, 0xc, 3, 1);
    MI_CpuFill8(gWirelessUi, 0, 0xc);
    gWirelessResult = 0;
    UiDsl_InitLoadDescriptor(&sp);
    sp.b = (u32)gWirelessResourceName;
    sp.c = 2;
    sp.d = 3;
    sp.e = 2;
    gWirelessUi->f0 = UiDsl_SubmitLoadDescriptor(&sp);
    if (gUiWindowSharedHelpLayoutResource == 0) {
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gWirelessHelpLayoutName, 2);
    }
    for (;;) {
        if (UiResource_AreLoadsComplete() != 0) break;
        self->cb(1);
    }
    UiTextPanel_AcquireGroup();
    gWirelessUi->f4 = UiObj_Create(0, 0x7c, Wireless_HandleUiMessage, 0);
    UiObj_SetVisible(gWirelessUi->f4, 0);
}
