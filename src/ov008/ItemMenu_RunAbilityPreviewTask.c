#include "types.h"

typedef struct {
    u8 pad[0xc];
    u32 fc;
    u32 f10;
} G;

typedef struct {
    u8 pad[8];
    s32 state;
} A;

extern G *gItemMenuAbilityPreviewContext;
extern u32 UiObj_Create();
extern void Msg_LoadGroup();
extern s32 MsgGroup_GetLoadState();
extern s32 UiResource_AreLoadsComplete();
extern s32 ItemInfo_GetSharedTexturePaletteSource();
extern s32 ItemInfo_GetSharedGraphicsData();
extern void UiObj_ShowTree();
extern s32 UiObj_TestRegistryAbsence();
extern void MsgGroup_Unload();
extern void Task_Kill();
extern void ItemMenu_HandleAbilityPreviewMessage();

void ItemMenu_RunAbilityPreviewTask(A *a)
{
    G *g = gItemMenuAbilityPreviewContext;
    switch (a->state) {
    case 0:
        if (g->f10 == 0) {
            g->f10 = UiObj_Create(0, 0x1dc, ItemMenu_HandleAbilityPreviewMessage, 0);
        }
        Msg_LoadGroup(5, 0x1f, 1);
        a->state = 1;
        break;
    case 1:
        if (MsgGroup_GetLoadState(0x1f) != 2) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        if (ItemInfo_GetSharedTexturePaletteSource() == 0) return;
        if (ItemInfo_GetSharedGraphicsData() == 0) return;
        UiObj_ShowTree(g->f10);
        a->state = 2;
        break;
    case 2:
        if (UiObj_TestRegistryAbsence(g->f10) == 0) return;
        g->f10 = 0;
        MsgGroup_Unload(0x1f);
        if (g->fc != 0) {
            Task_Kill(g->fc);
            g->fc = 0;
        }
        a->state = 3;
        break;
    }
}
