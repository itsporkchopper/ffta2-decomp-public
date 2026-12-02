#include "obj_window.h"

extern void Obj_BuildWindowTextPage(ObjMessageWindow *window, ObjWindowTextState *pageState, s32 sourceText, s32 sourceByteCount, s32 initializeRemainingBuffer, s32 flag);
extern void Obj_ResetMessageMarkerBouncePhase(void);

void Obj_BuildNextMessageWindowTextPage(ObjMessageWindow *window)
{
    s32 readCursor = window->text.nextPageCursor;
    Obj_BuildWindowTextPage(window, &window->text, readCursor, window->text.textByteCount - (readCursor - window->text.textBuffer), 0, 0);
    Obj_ResetMessageMarkerBouncePhase();
}
