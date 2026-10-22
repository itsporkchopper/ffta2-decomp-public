#include "types.h"

typedef struct {
    s8 state;
    u8 pad[0x1f];
} Ent;
extern Ent data_0212622c[];

u32 func_0201fa04(void)
{
    s32 i;
    Ent *e;
    e = data_0212622c;
    i = 0x5f;
    goto cond;
body:
    if (e->state == 0) {
        return 1;
    }
    i--;
    e++;
cond:
    if (i >= 0) goto body;
    return 0;
}
