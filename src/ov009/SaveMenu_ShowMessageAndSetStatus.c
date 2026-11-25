#include "types.h"

typedef struct C C;

extern void SaveMenu_ShowMessageAndWait(C *c, u32 a);
extern void func_0210ceb4(s32 a);

void SaveMenu_ShowMessageAndSetStatus(C *c, u32 a)
{
    SaveMenu_ShowMessageAndWait(c, a);
    func_0210ceb4(1);
}
