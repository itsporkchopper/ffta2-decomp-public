#include "types.h"
typedef struct { u16 v; u8 pad[30]; } E;
extern E gMsgGroupBaseMessageIds[];
s32 MsgGroup_GetNumber(s32 i)
{
    return gMsgGroupBaseMessageIds[i].v / 1000;
}
