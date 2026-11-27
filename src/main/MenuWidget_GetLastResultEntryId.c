#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } data_0211e47c;
u32 MenuWidget_GetLastResultEntryId(void)
{
    return data_0211e47c.h4;
}
