#include "types.h"
typedef struct { u8 p0[0x10]; u8 a; u8 b; } S;
extern S *func_020cb068(void);
BOOL func_020456c8(void) {
    S *s = func_020cb068();
    if (s->a == 8 && s->b == 0x96) return 1;
    return 0;
}
