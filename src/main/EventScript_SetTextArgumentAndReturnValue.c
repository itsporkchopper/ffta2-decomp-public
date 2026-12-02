#include "types.h"

extern void Text_SetPrimaryArgument(u32 primaryArgument);

s32 EventScript_SetTextArgumentAndReturnValue(s32 primaryArgument)
{
    Text_SetPrimaryArgument(primaryArgument);
    return primaryArgument;
}
