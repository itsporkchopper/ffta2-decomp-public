#include "types.h"
typedef struct { u8 p0[0x11]; struct { u8 v; u8 pad[3]; } e[4]; } S;
extern S *func_020cb068(void);
BOOL func_020457f4(void) {
    S *s = func_020cb068();
    if (s->e[0].v == 0x3d) return 1;
    if (s->e[1].v == 0x3d) return 1;
    if (s->e[2].v == 0x3d) return 1;
    return s->e[3].v == 0x3d;
}
