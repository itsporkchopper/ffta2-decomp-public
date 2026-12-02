#include "obj_window.h"

extern s32 TextObject_IsGlyphRevealCompleteById(s32 id, s32 i);

s32 Obj_IsFramedWindowGlyphRevealComplete(ObjFramedWindow *window, s32 textObjectIndex, s32 rowByteIndex)
{
    if (TextObject_IsGlyphRevealCompleteById(window->primaryLineTextObjectIds[textObjectIndex], rowByteIndex) != 0 || (textObjectIndex == 0 && rowByteIndex == 0)) {
        return 1;
    } else {
        return 0;
    }
}
