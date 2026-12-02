#include "obj_window.h"

extern void Obj_BuildWindowTextPage(ObjFramedWindow *window, ObjWindowTextState *pageState, s32 sourceText, s32 sourceByteCount, s32 initializeRemainingBuffer, s32 flag);

void Obj_BuildNextFramedWindowTextPage(ObjFramedWindow *window)
{
    s32 nextPageCursor = window->text.nextPageCursor;
    Obj_BuildWindowTextPage(window, &window->text, nextPageCursor, window->text.textByteCount - (nextPageCursor - window->text.textBuffer), 0, window->useHeap8ForGlyphUpload);
}
