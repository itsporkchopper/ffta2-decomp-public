#include "types.h"
extern u8 *Battle_GetContext(void);
typedef struct { u8 b : 1; } B;
void func_0208328c(u32 v)
{
    u8 *p = Battle_GetContext();
    ((B *)(p + 0xc458))->b = (u8)v;
}
