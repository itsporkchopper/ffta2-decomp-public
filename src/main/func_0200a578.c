#include "types.h"
typedef struct { u32 a; u32 b; u8 c; u8 pad[3]; } E;
extern E gSndAlarmCallbacks[];
u8 func_0200a578(u32 i, u32 a, u32 b) {
    E *e;
    gSndAlarmCallbacks[i].a = a;
    e = &gSndAlarmCallbacks[i];
    e->b = b;
    return ++e->c;
}
