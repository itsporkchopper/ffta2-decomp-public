#include "types.h"
typedef struct { u8 p[7]; s8 queueCount; s16 q[6]; } Q;
extern Q *SaveData_GetEventState(void);
s8 EventScript_GetQueueCount(void)
{
    return SaveData_GetEventState()->queueCount;
}
