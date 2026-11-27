#include "types.h"

typedef struct C C;

extern void SaveMenu_ShowMessageAndWait(C *c, u32 a);
extern void SaveMenu_SetOperationStatus(s32 a);

void SaveMenu_ShowMessageAndSetStatus(C *c, u32 a)
{
    SaveMenu_ShowMessageAndWait(c, a);
    SaveMenu_SetOperationStatus(1);
}
