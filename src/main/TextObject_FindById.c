#include "types.h"

typedef struct TextObjectNode { u8 pad0[4]; struct TextObjectNode *next; s16 id; } TextObjectNode;
extern TextObjectNode *gTextObjectLists;

TextObjectNode *TextObject_FindById(s32 id)
{
    TextObjectNode *textObject;
    if (id == -1) return 0;
    textObject = gTextObjectLists;
    goto cond;
body:
    if (id == textObject->id) return textObject;
    textObject = textObject->next;
cond:
    if (textObject != 0) goto body;
    return 0;
}
