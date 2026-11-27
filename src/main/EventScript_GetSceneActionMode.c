#include "types.h"
extern u8 *SaveData_GetEventState(void);
u8 EventScript_GetSceneActionMode(void)
{
    return SaveData_GetEventState()[4];
}
