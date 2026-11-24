#include "types.h"

extern s32 MenuTransition_Start(s32 a, s32 b);
extern void ItemInfo_SetUnit(s32 a);

s32 func_02111714(s32 a)
{
    s32 r = MenuTransition_Start(0x12, 0);
    ItemInfo_SetUnit(a);
    return r;
}
