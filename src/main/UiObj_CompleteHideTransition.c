#include "types.h"

typedef struct UiObjectTransitionAccess {
    u8 pad0[0x62];
    u8 transitionState;
    u8 pad63[0x15];
    u32 g0 : 6;
    u32 g6 : 1;
    u32 g7 : 1;
} UiObjectTransitionAccess;

extern s32 UiObj_PollVisibilityTransition(UiObjectTransitionAccess *object);
extern void UiObj_Destroy(UiObjectTransitionAccess *object);
extern void UiObj_SetVisibilityFlag(UiObjectTransitionAccess *object, s32 visibilityValue);

s32 UiObj_CompleteHideTransition(UiObjectTransitionAccess *object)
{
    if (UiObj_PollVisibilityTransition(object) != 0 && object->transitionState == 1) {
        if (((*(u32 *)((u8 *)object + 0x78) << 26) >> 31) != 0) {
            UiObj_Destroy(object);
            return 1;
        }
        UiObj_SetVisibilityFlag(object, 0);
    }
    return 0;
}
