#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u8 *SaveData_GetEventState(void)
{
    return (u8 *)&SaveData_GetMainBlock()->eventState;
}
