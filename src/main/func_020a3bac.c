#include "types.h"
typedef struct { s32 f0; s32 f4; u8 f8; u8 pad[0xf]; } E;
extern E data_0212f32c[];
extern void func_02009594(void *, s32, s32);
E *func_020a3bac(void) {
    E *e = data_0212f32c;
    s32 i = 0;
    goto cond;
body:
    if (e->f8 == 0) {
        func_02009594(e, 0, 0x18);
        return e;
    }
    i++;
    e++;
cond:
    if (i < 0x14) goto body;
    return 0;
}
