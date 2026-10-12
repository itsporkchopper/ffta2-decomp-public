#include "types.h"
void func_ov004_02133f94(u16 *map, s32 x, s32 y, u16 v, u16 w) { s32 i = (y << 5) + x; *(u16*)((u8*)map + i*2)=v; (map+i)[1]=v; (map+i)[32]=w; (map+i)[33]=w; }
