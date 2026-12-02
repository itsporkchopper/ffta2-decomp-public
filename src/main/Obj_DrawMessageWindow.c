#include "obj_window.h"
extern void Obj_DrawWindowFrame(ObjWindow *window, int depthOffset);
extern void Obj_DrawChoiceIndicators(ObjWindowChoiceState *choiceState, int depthOffset);
extern void Obj_DrawBouncingMessageMarker(ObjMessageWindow *window, s32 faceTextureEnabled, s32 placementMode);
extern void EventScript_DrawChoiceFaceTexture(s32 x, s32 y, int depthValue);
void Obj_DrawMessageWindow(ObjMessageWindow *window)
{
    s32 x;
    ObjWindowChoiceState *choiceState = &window->text.choices;
    Obj_DrawWindowFrame(&window->base, 0x2bc);
    if (window->text.state == 7) Obj_DrawChoiceIndicators(choiceState = &window->text.choices, 0x1f4);
    if (window->text.pageAdvanceMode == 1 && window->text.state == 2 && choiceState->choiceCount == 0)
        Obj_DrawBouncingMessageMarker(window, window->faceTextureEnabled, window->placementMode);
    if (window->faceTextureEnabled == 0) return;
    switch (window->placementMode) {
    case 0:
    case 2:
        x = window->base.x;
        break;
    case 1:
    case 3:
        x = (s16)(window->base.x + window->base.width);
        break;
    }
    EventScript_DrawChoiceFaceTexture(x, (s16)(window->base.y + window->base.height - 6), 0x258);
}
