#include "types.h"
typedef struct { u8 p[0x12]; u8 b12; } C;
extern C *func_020cb288(u32 id);
BOOL MenuWidget_HasAlternateEntryGridMessage(u32 id)
{
    C *c = func_020cb288(id);
    if (c == 0) return 0;
    if (id >= 0x200) return 0;
    return c->b12 != 0xfe;
}
