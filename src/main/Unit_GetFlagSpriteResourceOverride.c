#include "types.h"
typedef struct { u8 p[2]; u16 a; } S;
extern S *func_020cb59c(s32 i);
extern BOOL BitArray_Test(u32 a, s32 i);
u32 Unit_GetFlagSpriteResourceOverride(u32 v)
{
    s32 i;
    if (v != 0) {
        i = 0;
        goto cond;
body:
        if (BitArray_Test(v, i) != 0) {
            S *s = func_020cb59c(i);
            if (s == 0) goto end;
            if (s->a != 0) return s->a;
        }
        i++;
cond:
        if (i < 0x49) goto body;
    }
end:
    return 0;
}
