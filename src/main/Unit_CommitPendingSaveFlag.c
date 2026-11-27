#include "types.h"

typedef struct { u8 pad[4]; u16 h4; } T;
extern T *Unit_GetProperty(void *, s32);
extern void SaveData_SetFlag(u32, s32);

void Unit_CommitPendingSaveFlag(void *a)
{
    T *t = Unit_GetProperty(a, 1);
    if (t == 0 || t->h4 == 0) return;
    SaveData_SetFlag(t->h4, 1);
    t->h4 = 0;
}
