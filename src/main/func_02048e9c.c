#include "types.h"
typedef struct { u8 p[4]; u16 a; } S;
extern S *func_020cb59c(s32 i);
extern BOOL func_0208a674(u32 a, s32 i);
#pragma opt_propagation off
u32 func_02048e9c(u32 v, s32 *out)
{
    u32 zero;
    u32 one;
    s32 i;
    *out = -1;
    if (v != 0) {
        i = 0; zero = i; one = 1;
        goto cond;
body:
        if (func_0208a674(v, i) != 0) {
            S *s = func_020cb59c(i);
            u32 ok;
            if (s == 0) goto end;
            ok = (s->a < 0xff) ? one : zero;
            if (ok) {
                *out = i;
                return s->a;
            }
        }
        i++;
cond:
        if (i < 0x49) goto body;
    }
end:
    return 1;
}
#pragma opt_propagation reset
