#include "types.h"
typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 pad7d[3];
    s32 a0 : 1;
    s32 a1 : 1;
    s32 arest : 30;
    u8 pad84[0xd4 - 0x84];
    u16 fd4;
    u8 padd6[0xf8 - 0xd6];
    u32 f8;
    s32 c0 : 1;
    s32 c1 : 1;
    s32 c2 : 1;
    s32 c3 : 1;
} O;
u32 MenuWidget_CanChangeCompositeEntry(O *o)
{
    if (o == 0) return 0;
    if (o->f7c != 4) return 0;
    if (o->a0 == 0 || o->c3 == 0) return 0;
    if (o->f8 != 0) return 0;
    if (o->fd4 != 0) return 0;
    if (o->c1 != 0 || o->a1 != 0 || o->c0 != 0) return 0;
    return 1;
}
