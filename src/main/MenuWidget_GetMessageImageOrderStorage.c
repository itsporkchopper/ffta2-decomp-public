#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u8 *MenuWidget_GetMessageImageOrderStorage(u32 i)
{
    if (i >= 0x80) return 0;
    return &SaveData_GetMainBlock()->messageImageOrder[i];
}
