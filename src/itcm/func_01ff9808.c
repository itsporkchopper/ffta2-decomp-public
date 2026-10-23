#include "types.h"
u32 func_01ff9808(s32 a,s32 b,s32 c,s32 d){
    s32 bl, g, x2, r, x1, x3;
    x1=a&31; r=x1+(d*((b&31)-x1))/c;
    x2=(a>>5)&31; g=x2+(d*(((b>>5)&31)-x2))/c;
    x3=(a>>10)&31; bl=x3+(d*(((b>>10)&31)-x3))/c;
    if (r > 0x1f) r = 0x1f; if (r < 0) r = 0; if (g > 0x1f) g = 0x1f; if (g < 0) g = 0; if (bl > 0x1f) bl = 0x1f; if (bl < 0) bl = 0;
    return r|(g<<5)|(bl<<10);}
