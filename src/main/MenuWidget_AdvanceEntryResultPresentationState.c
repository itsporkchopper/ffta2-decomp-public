#include "types.h"
typedef struct { u8 a : 4; u8 b : 3; u8 c : 1; } S;
extern S *func_020f21b8();
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
void MenuWidget_AdvanceEntryResultPresentationState(u32 x)
{
    switch (func_020f21b8()->a) {
    case 5:
        MenuWidget_TransitionEntryState(x, 6, 0);
        break;
    case 10:
        MenuWidget_TransitionEntryState(x, 11, 0);
        break;
    }
}
