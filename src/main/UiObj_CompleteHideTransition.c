#include "types.h"

typedef struct O {
    u8 pad0[0x62];
    u8 f62;
    u8 pad63[0x15];
    u32 g0 : 6;
    u32 g6 : 1;
    u32 g7 : 1;
} O;

extern s32 UiObj_PollVisibilityTransition(O *o);
extern void UiObj_Destroy(O *o);
extern void UiObj_SetVisibilityFlag(O *o, s32 x);

s32 UiObj_CompleteHideTransition(O *o)
{
    if (UiObj_PollVisibilityTransition(o) != 0 && o->f62 == 1) {
        if (((*(u32 *)((u8 *)o + 0x78) << 26) >> 31) != 0) {
            UiObj_Destroy(o);
            return 1;
        }
        UiObj_SetVisibilityFlag(o, 0);
    }
    return 0;
}
