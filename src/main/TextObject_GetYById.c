#include "types.h"

typedef struct TextObjectNode { u8 pad0[4]; struct TextObjectNode *next; s16 id; s16 x; s16 y; } TextObjectNode;
extern TextObjectNode *gTextObjectLists;

s32 TextObject_GetYById(s32 textObjectId)
{
    TextObjectNode *textObject = gTextObjectLists;
    goto cond;
body:
    if (textObjectId == textObject->id) return textObject->y;
    textObject = textObject->next;
cond:
    if (textObject != 0) goto body;
    return 0;
}
