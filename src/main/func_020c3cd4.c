#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 func_02082a98(u8 *g);
s32 func_020c3cd4(void)
{
    return func_02082a98(Battle_GetContext());
}
