#include "types.h"

typedef struct TextObjectNode { u8 pad0[4]; struct TextObjectNode *next; } TextObjectNode;
extern TextObjectNode *gTextObjectLists;
extern void TextObject_Destroy(TextObjectNode *n);

void TextObject_DestroyAll(void)
{
    TextObjectNode *textObject = gTextObjectLists;
    TextObjectNode *nextTextObject;
    goto cond;
body:
    nextTextObject = textObject->next;
    TextObject_Destroy(textObject);
    textObject = nextTextObject;
cond:
    if (textObject != 0) goto body;
}
