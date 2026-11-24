#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *SaveData_GetEventState(void);
s16 EventScript_PeekQueuedScript(void)
{
    return SaveData_GetEventState()->q[0];
}
