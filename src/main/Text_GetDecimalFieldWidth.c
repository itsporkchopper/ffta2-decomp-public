#include "types.h"

extern u32 func_0208592c(u32, u32);
extern u32 _u32_div_f(u32, u32);

u32 Text_GetDecimalFieldWidth(u32 value)
{
    u32 i = 10;
    u32 ten = 10;
    goto cond;
body:
    if (value / func_0208592c(ten, i) != 0) {
        return i + 1;
    }
    i--;
cond:
    if (i >= 1) goto body;
    return 1;
}
