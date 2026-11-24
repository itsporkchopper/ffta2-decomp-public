#include "types.h"
extern s32 MsgGroup_FindIndex();
extern s32 MsgGroup_GetNumber();
s32 func_02084888()
{
    return MsgGroup_GetNumber(MsgGroup_FindIndex());
}
