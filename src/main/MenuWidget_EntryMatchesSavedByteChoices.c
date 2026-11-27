#include "types.h"
typedef struct { u8 pad[3]; u8 pad3 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1; } T;
extern T *SystemData_GetMenuEntryDefinition(void);
extern s32 MenuWidget_EvaluateSavedByteChoices(s32 *a, s32 n);
BOOL MenuWidget_EntryMatchesSavedByteChoices(void)
{
    s32 a[6];
    T *t = SystemData_GetMenuEntryDefinition();
    a[0] = t->f1;
    a[1] = t->f2;
    a[2] = t->f3;
    a[3] = t->f4;
    a[4] = t->f5;
    a[5] = t->f6;
    return MenuWidget_EvaluateSavedByteChoices(a, 6) == 1;
}
