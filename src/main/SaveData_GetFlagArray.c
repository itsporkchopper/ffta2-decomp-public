#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u8 *SaveData_GetFlagArray(void)
{
    return SaveData_GetMainBlock()->flags;
}
