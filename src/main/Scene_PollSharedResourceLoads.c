#include "types.h"

extern void UiResource_UpdateLoadRequests(void);
extern s32 SystemData_PollLoads(void);
extern s32 MsgGroup_PollAllPendingLoads(void);
extern s32 Scene_GetSubmode(void);
extern s32 Text_LoadInlineItemIcon(s32 itemId, s32 inlineItemIconIndex);
extern s32 UiResource_AreLoadsComplete(void);

s32 Scene_PollSharedResourceLoads(void)
{
    s32 a;
    s32 b;

    UiResource_UpdateLoadRequests();
    a = SystemData_PollLoads();
    b = MsgGroup_PollAllPendingLoads();
    if (Scene_GetSubmode() == 7) {
        if (Text_LoadInlineItemIcon(0x27b, 0) == 0) {
            return 0;
        }
    }
    return UiResource_AreLoadsComplete() != 0 && a != 0 && b != 0;
}
