#include "types.h"

extern struct { u8 pad[4]; s16 itemId; u16 pad2; s32 viewKind; u8 pad3[0x1c]; s32 unitTypeEquipmentPermissionViewActive; } gItemInfoState;
extern s32 MenuTransition_Start(s32, s32);

s32 ItemInfo_RequestItemTransition(s32 itemId, s32 selectItemViewExitRoute, s32 taskContextAddress)
{
    if (gItemInfoState.unitTypeEquipmentPermissionViewActive != 0) return 0;
    gItemInfoState.itemId = itemId;
    if (selectItemViewExitRoute != 0 || gItemInfoState.viewKind == 2) return MenuTransition_Start(7, taskContextAddress);
    if (gItemInfoState.viewKind != 1) return 0;
    return MenuTransition_Start(0xf, taskContextAddress);
}