#include "types.h"
typedef struct { u8 p[4]; u16 a; } S;
extern S *func_020cb59c(s32 i);
extern BOOL func_0208a674(u32 a, s32 i);
u32 func_02048e9c(u32 v, s32 *out)
{
    s32 i;
    *out = -1;
    if (v != 0) {
        for (i = 0; i < 0x49; i++) {
            if (func_0208a674(v, i) != 0) {
                S *s = func_020cb59c(i);
                if (s == 0) break;
                if (s->a < 0xff) {
                    *out = i;
                    return s->a;
                }
            }
        }
    }
    return 1;
}
