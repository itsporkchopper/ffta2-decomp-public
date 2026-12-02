#include "obj_window.h"
void Obj_SetChoiceIndicatorsVisible(ObjListWindow *listWindow, s32 visible) { switch (visible) { default: listWindow->choiceIndicatorsVisible = 1; break; case 0: listWindow->choiceIndicatorsVisible = 0; } }
