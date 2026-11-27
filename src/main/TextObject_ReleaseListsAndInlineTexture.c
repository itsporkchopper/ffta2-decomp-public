#include "types.h"

extern void TextObject_ResetLists(void);
extern void Text_ReleaseInlineGraphicsTexture(void);

void TextObject_ReleaseListsAndInlineTexture(void)
{
    TextObject_ResetLists();
    Text_ReleaseInlineGraphicsTexture();
}
