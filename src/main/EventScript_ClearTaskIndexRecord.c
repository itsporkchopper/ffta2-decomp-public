#include "types.h"
typedef struct { u8 a; u8 b; u16 c; } A;
extern A data_0212ef62[];
void EventScript_ClearTaskIndexRecord(s32 i)
{
    if (data_0212ef62[i].a == 0xff) return;
    data_0212ef62[i].b = 0;
    data_0212ef62[i].a = 0xff;
}
