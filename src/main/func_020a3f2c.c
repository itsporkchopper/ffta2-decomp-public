#include "types.h"
typedef struct { s32 f0; s32 f4; u8 f8; u8 pad[0xf]; } E;
typedef struct { u8 pad[0x18]; E *f18; } O;
extern E gUiResourceLoadRequests[];
s32 func_020a3f2c(s32 o) {
    E *e = gUiResourceLoadRequests;
    E *t;
    if (o == 0) {
        return 1;
    }
    t = ((O *)o)->f18;
    if (t == 0) {
        return 1;
    }
    o = 0;
    goto cond;
body:
    if (t == e) {
        if (e->f8 == 0) {
            return 1;
        }
        return 0;
    }
    o++;
    e++;
cond:
    if (o < 0x14) goto body;
    return 1;
}
