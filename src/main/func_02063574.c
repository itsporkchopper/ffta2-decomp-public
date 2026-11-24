#include "types.h"
typedef struct { u8 pad[0x14]; u32 lo : 15; u32 f : 1; } B;
extern BOOL func_02063524(u32 o);
extern B *Unit_GetProperty(u32 o, s32 k);
void func_02063574(u32 o)
{
    if (!func_02063524(o)) return;
    Unit_GetProperty(o, 1)->f = 1;
}
