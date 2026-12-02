#include "obj_window.h"

extern void TextObject_DestroyThunk(void *textObject);
extern void TextObject_DestroyById(s32 textObjectId);


#pragma opt_lifetimes off
void Obj_DestroyListTextObjects(ObjListWindow *listWindow)
{
    s32 i = 0;
    ObjListWindow *s = listWindow;
    s32 z = i;
    goto c1;
b1:
    if (s->primaryRowTextObjects[i] == 0) goto e1;
    TextObject_DestroyThunk(s->primaryRowTextObjects[i]);
    s->primaryRowTextObjects[i] = (void *)z;
    i++;
c1:
    if (i < s->choiceCount) goto b1;
e1:
    i = 0;
    z = i;
    goto c2;
b2:
    TextObject_DestroyThunk(s->secondaryRowTextObjects[i]);
    s->secondaryRowTextObjects[i] = (void *)z;
    i++;
c2:
    if (i < s->choiceCount) goto b2;
    TextObject_DestroyById(s->extraTextObjectId);
    s->extraTextObjectId = -1;
}
