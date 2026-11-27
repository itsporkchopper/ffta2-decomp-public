#include "types.h"

extern u8 gTextObjectLists[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Text_InitializeInlineGraphicsState(void);

void TextObject_InitListsAndInlineIconState(void)
{
    MI_CpuFill8(gTextObjectLists, 0, 12);
    Text_InitializeInlineGraphicsState();
}
