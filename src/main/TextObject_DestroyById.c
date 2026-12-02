#include "types.h"

typedef struct TextObjectNode { u8 pad0[4]; struct TextObjectNode *next; s16 id; } TextObjectNode;
extern TextObjectNode *gTextObjectLists;
extern void TextObject_Destroy(TextObjectNode *n);

void TextObject_DestroyById(s32 textObjectId)
{
    TextObjectNode *textObject;
    if (textObjectId == -1) return;
    textObject = gTextObjectLists;
    goto cond;
body:
    if (textObjectId == textObject->id) {
        TextObject_Destroy(textObject);
        return;
    }
    textObject = textObject->next;
cond:
    if (textObject != 0) goto body;
}
