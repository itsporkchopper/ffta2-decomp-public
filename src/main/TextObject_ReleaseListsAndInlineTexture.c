#include "types.h"

extern void TextObject_ResetLists(void);
extern void func_0204b7b4(void);

void TextObject_ReleaseListsAndInlineTexture(void)
{
    TextObject_ResetLists();
    func_0204b7b4();
}
