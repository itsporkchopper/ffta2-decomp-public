#include "types.h"
extern s32 MsgGroup_FindIndex();
extern s32 MsgGroup_GetNumber();
s32 Msg_GetGroupNumber()
{
    return MsgGroup_GetNumber(MsgGroup_FindIndex());
}
