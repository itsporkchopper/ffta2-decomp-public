#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *SaveData_GetEventState(void);
void EventScript_PopQueuedScript(void)
{
    Q *q = SaveData_GetEventState();
    s32 i = 0;
    goto c;
b:
    q->q[i] = q->q[i + 1];
    i++;
c:
    if (i < q->n - 1) goto b;
    q->n = q->n - 1;
    q->q[q->n] = 0;
}
