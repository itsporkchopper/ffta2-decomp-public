#include "types.h"
typedef struct { u8 a; u8 p[3]; u32 f; } S;
BOOL Battle_IsTileInfoAllowedForMapObjectPlacement(S *s) {
    BOOL r;
    if (s->a == 0) return 0;
    switch (s->f & 0x2000025f) { default: r = 0; break; case 0: r = 1; }
    return r;
}
