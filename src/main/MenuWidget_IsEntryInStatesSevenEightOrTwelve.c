#include "types.h"
extern void *func_020f21b8(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(void *r);
s32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 id)
{
    if (id >= 0x200) return 0;
    return MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(func_020f21b8(id));
}
