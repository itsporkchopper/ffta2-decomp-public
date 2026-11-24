#include "types.h"
typedef struct { s32 a; s32 b; } E;
typedef struct { u8 pad[7]; u8 f7; E *f8; } O;
E *UiTexture_GetRect(O *o, s32 i) {
    s32 n;
    if (o == 0) {
        return 0;
    }
    if (i < 0) {
        n = 0;
    } else {
        n = o->f7 - 1;
        if (i <= n) {
            n = i;
        }
    }
    return o->f8 + n;
}
