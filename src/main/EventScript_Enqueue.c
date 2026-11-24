#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *SaveData_GetEventState(void);
void EventScript_Enqueue(s16 v)
{
    Q *q = SaveData_GetEventState();
    s32 n = q->n;
    q->n = n + 1;
    q->q[n] = v;
}
