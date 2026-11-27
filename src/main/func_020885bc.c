#include "types.h"

extern void UiResource_UpdateLoadRequests(void);
extern s32 SystemData_PollLoads(void);
extern s32 MsgGroup_PollAllPendingLoads(void);
extern s32 Scene_GetSubmode(void);
extern s32 func_0204bb00(s32 a, s32 b);
extern s32 UiResource_AreLoadsComplete(void);

s32 func_020885bc(void)
{
    s32 a;
    s32 b;

    UiResource_UpdateLoadRequests();
    a = SystemData_PollLoads();
    b = MsgGroup_PollAllPendingLoads();
    if (Scene_GetSubmode() == 7) {
        if (func_0204bb00(0x27b, 0) == 0) {
            return 0;
        }
    }
    return UiResource_AreLoadsComplete() != 0 && a != 0 && b != 0;
}
