#include "types.h"
typedef struct { u8 p0[0xd]; u8 d; } S;
extern S *func_020cb068(void);
BOOL func_02045cfc(s32 unused, s32 *out) {
    BOOL r = 1;
    S *s = func_020cb068();
    *out = 0;
    switch (s->d) {
    case 1:
        *out = 0;
        break;
    case 4:
        *out = 1;
        r = 0;
        break;
    case 5:
        *out = 1;
        break;
    case 12:
        *out = 2;
        r = 0;
        break;
    case 13:
        *out = 2;
        break;
    }
    return r;
}
