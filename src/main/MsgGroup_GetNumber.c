#include "types.h"
typedef struct { u16 v; u8 pad[30]; } E;
extern E data_0212e4ec[];
s32 MsgGroup_GetNumber(s32 i)
{
    return data_0212e4ec[i].v / 1000;
}
