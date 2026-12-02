#include "obj_window.h"
extern void MI_CpuFill8(void *p, int v, int n);
void Obj_InitBaseState(ObjWindow *object)
{
    MI_CpuFill8(object, 0, OBJ_WINDOW_SIZE);
    object->id = -1;
    object->kind = -1;
    object->titles[0].titleSelector = 0;
    object->titles[1].titleSelector = 0;
    object->frameColor = 0x7fff;
    object->frameAlpha = 0x1f;
    object->screenOverlayAlpha = 0x10;
    object->glyphPaletteOffset = 0;
}
