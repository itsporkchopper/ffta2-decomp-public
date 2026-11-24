#include "types.h"
typedef struct { s32 f0; s32 f4; u8 f8; u8 pad[0xf]; } E;
extern E data_0212f32c[];
s32 UiResource_AreLoadsComplete(void) {
    E *e = data_0212f32c;
    s32 i = 0;
    goto cond;
body:
    if (e->f8 != 0) {
        return 0;
    }
    i++;
    e++;
cond:
    if (i < 0x14) goto body;
    return 1;
}
