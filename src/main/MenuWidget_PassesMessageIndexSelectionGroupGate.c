#include "types.h"
typedef struct { u16 h[16]; u8 pad[1]; u8 f; } L;
typedef struct { u8 pad[0x13a0]; L l; } W;
extern W *SaveData_GetSecondaryBlockThunk(void);
extern void *MenuWidget_GetSavedEntryRecord(u32);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(void *);
s32 MenuWidget_PassesMessageIndexSelectionGroupGate(void)
{
    L *p;
    s32 i;
    u8 n;
    p = &SaveData_GetSecondaryBlockThunk()->l;
    if (p->f & 1) return 0;
    if (p->h[0] == 0) return 1;
    n = 0;
    i = 0;
    goto cond;
body:
    if (p->h[i] == 0) goto done;
    if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidget_GetSavedEntryRecord(p->h[i])) == 0) n++;
    i++;
cond:
    if (i < 8) goto body;
done:
    if (n >= 2) return 0;
    return 1;
}
