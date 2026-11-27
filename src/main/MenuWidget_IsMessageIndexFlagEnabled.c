#include "types.h"

typedef struct { u16 f0; u16 f2; } R;
extern R *SystemData_GetMessageIndexRecord(void);
extern s32 SaveData_GetFlag(u32);

s32 MenuWidget_IsMessageIndexFlagEnabled(s32 a)
{
    u32 h;
    s32 f;
    if (a == 0) return 0;
    h = SystemData_GetMessageIndexRecord()->f2;
    f = 0;
    if (h != 0) {
        if (SaveData_GetFlag(h) == 0) return 0;
        f = 1;
    }
    if (f == 0) return 0;
    return 1;
}
