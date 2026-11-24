#include "types.h"
typedef struct { u32 a; u32 b; u8 c; u8 pad[3]; } E;
extern E gSndAlarmCallbacks[];
void SNDi_IncAlarmId(u32 i) {
    E *e = &gSndAlarmCallbacks[i];
    e->c++;
}
