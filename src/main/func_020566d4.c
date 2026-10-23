#include "types.h"
extern u8 *func_02053150(s32 id);
void func_020566d4(s32 id, u16 v)
{
    *(u16 *)(func_02053150(id) + 0x82e) = v;
}
