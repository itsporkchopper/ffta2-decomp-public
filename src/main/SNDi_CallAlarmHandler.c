#include "types.h"
typedef struct { void (*f)(u32); u32 b; u8 c; u8 pad[3]; } E;
extern E gSndAlarmCallbacks[];
void SNDi_CallAlarmHandler(u32 v) {
    E *e = &gSndAlarmCallbacks[(u8)v];
    if ((u8)((s32)v >> 8) != e->c) return;
    if (e->f == 0) return;
    e->f(e->b);
}
