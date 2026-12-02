#include "obj_window.h"

extern void Obj_DrawWindowFrame(ObjWindow *window, s32 depthOffset);
extern void Obj_DrawChoiceIndicators(ObjWindowChoiceState *choiceState, s32 depthOffset);

void Obj_DrawFramedWindow(ObjFramedWindow *window)
{
    if (window->frameStyle != 1) {
        Obj_DrawWindowFrame(&window->base, 200);
    }
    if (window->text.state != 7) return;
    if (window->base.statusCode != 3 && window->base.statusCode < 7) return;
    if (window->base.drawEnabled != 1) return;
    Obj_DrawChoiceIndicators(&window->text.choices, 100);
}
