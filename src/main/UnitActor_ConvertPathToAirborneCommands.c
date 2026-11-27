#include "types.h"
typedef struct { u8 a, b, c, d; } E;
void UnitActor_ConvertPathToAirborneCommands(void *unused, u8 *b)
{
    E *p;
    s32 i;
    b[1] = 0x10;
    p = (E *)(b + 4);
    i = 0;
    goto cond;
body:
    p->b = 0x11;
    p++;
    i++;
cond:
    if (p->b != 0xff) goto body;
    if (i > 1) {
        ((u8 *)p)[-3] = 0x12;
        return;
    }
    p[1] = p[0];
    p->b = 0x12;
    p[1].b = 0xff;
}
