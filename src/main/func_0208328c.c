#include "types.h"
extern u8 *func_020672ec(void);
typedef struct { u8 b : 1; } B;
void func_0208328c(u32 v)
{
    u8 *p = func_020672ec();
    ((B *)(p + 0xc458))->b = (u8)v;
}
