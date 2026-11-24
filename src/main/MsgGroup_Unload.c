#include "types.h"
extern s32 MsgGroup_FindIndex();
extern void MsgGroup_FreeEntry();
void MsgGroup_Unload(s32 x)
{
    MsgGroup_FreeEntry(MsgGroup_FindIndex((u16)(x * 1000)));
}
