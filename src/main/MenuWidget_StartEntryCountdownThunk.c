#include "types.h"
extern s32 MenuWidget_StartEntryCountdown();
s32 MenuWidget_StartEntryCountdownThunk()
{
    return MenuWidget_StartEntryCountdown();
}
