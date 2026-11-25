#include "types.h"

extern void Msg_GetString(u32, s32 *, s32 *);
extern void NameEntry_WriteCharacter(u8 *, s32);

void NameEntry_WriteMessageCharacter(u8 *o, u32 id)
{
    s32 a, b;
    Msg_GetString(id, &a, &b);
    NameEntry_WriteCharacter(o, a);
}
