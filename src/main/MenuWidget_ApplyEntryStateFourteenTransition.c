#include "types.h"
extern void MenuWidget_GetSavedEntryRecord();
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
void MenuWidget_ApplyEntryStateFourteenTransition(u32 x)
{
    MenuWidget_GetSavedEntryRecord();
    MenuWidget_TransitionEntryState(x, 0xe, 0);
}
