#include "types.h"

extern u8 gTextObjectLists[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_0204b738(void);

void TextObject_InitListsAndInlineIconState(void)
{
    MI_CpuFill8(gTextObjectLists, 0, 12);
    func_0204b738();
}
