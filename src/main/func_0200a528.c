#include "types.h"
typedef struct { u32 a; u32 b; u8 c; u8 pad[3]; } E;
extern E gSndAlarmCallbacks[];
void func_0200a528(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        gSndAlarmCallbacks[i].a = 0;
        gSndAlarmCallbacks[i].b = 0;
        gSndAlarmCallbacks[i].c = 0;
    }
}
