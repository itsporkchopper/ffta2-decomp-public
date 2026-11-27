#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } data_0211e47c;
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);
u32 MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(void)
{
    if (data_0211e47c.h2 == -1) {
        MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
        if (data_0211e47c.h2 == -1) return 0;
    }
    return (u16)data_0211e47c.h2;
}
