#include "types.h"

extern u8 gTextObjectLists[];
extern void TextObject_DestroyAll(void);
extern void TextObject_ClearSecondaryList(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void TextObject_ResetLists(void)
{
    TextObject_DestroyAll();
    TextObject_ClearSecondaryList();
    MI_CpuFill8(gTextObjectLists, 0, 12);
}
