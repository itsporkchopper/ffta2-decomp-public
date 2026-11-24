#include "types.h"

extern void Text_SetPrimaryArgument(void);

s32 EventScript_SetTextArgumentAndReturnValue(s32 a)
{
    Text_SetPrimaryArgument();
    return a;
}
