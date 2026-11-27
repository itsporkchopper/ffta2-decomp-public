#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; void (*fc)(s32); } S;
typedef struct { u32 f0; u32 f4; u8 f8; u8 f9; } L;
extern u8 gItemMenuListLayoutLoadKeyStorage[];
extern u8 gItemMenuHelpLayoutLoadKeyStorage[];
extern u32 gUiWindowSharedHelpLayoutResource;
extern void ResourceHeap_Shutdown(void);
extern void ResourceHeap_InitCompactLayout(void);
extern void UiDsl_InitLoadDescriptor(void *);
extern void UiDsl_SubmitLoadDescriptor(void *);
extern void ItemMenu_SetSharedLayoutResource(void);
extern u32 UiLayout_Load(void *, u32);
extern void ItemIcon_StartBankLoad(s32, s32);
extern void ItemIcon_StartPaletteLoad(s32);
extern void SystemData_LoadTable(s32, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 ItemIcon_PollLoads(void);
extern s32 SystemData_PollLoads(void);
extern void UiTextPanel_AcquireGroup(void);

void ItemMenu_LoadListResources(S *a, s32 b)
{
    L l;
    s32 i;
    if (b == 0) {
        ResourceHeap_Shutdown();
        ResourceHeap_InitCompactLayout();
    }
    UiDsl_InitLoadDescriptor(&l);
    l.f4 = (u32)gItemMenuListLayoutLoadKeyStorage;
    l.f8 = 2;
    l.f9 = 3;
    UiDsl_SubmitLoadDescriptor(&l);
    ItemMenu_SetSharedLayoutResource();
    if (b == 0) {
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gItemMenuHelpLayoutLoadKeyStorage, 2);
    }
    if (b == 0) {
        i = 0;
        goto cond;
    body:
        ItemIcon_StartBankLoad(i, 4);
        i++;
    cond:
        if (i < 3) goto body;
        ItemIcon_StartPaletteLoad(5);
    }
    if (b == 0) {
        SystemData_LoadTable(0x19, -1);
        SystemData_LoadTable(0x1a, -1);
    }
    for (;;) {
        if (UiResource_AreLoadsComplete() != 0 && ItemIcon_PollLoads() != 0 && SystemData_PollLoads() != 0) break;
        a->fc(1);
    }
    if (b != 0) return;
    UiTextPanel_AcquireGroup();
}
