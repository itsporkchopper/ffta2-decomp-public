#include "obj_window.h"
typedef struct { u8 value; u8 pad[3]; } WindowFramePresetEntry;
extern ObjWindow *Obj_FindById(s32 objectId);
extern WindowFramePresetEntry gObjFirstWindowFramePresetRed[], gObjFirstWindowFramePresetGreen[], gObjFirstWindowFramePresetBlue[], gObjFirstWindowFramePresetAlpha[];

void Obj_SetWindowFrameColorPreset(s32 objectId, s32 presetIndex)
{
    ObjFramedWindow *window = (ObjFramedWindow *)Obj_FindById(objectId);
    if (window->frameStyle != 2) return;
    window->base.frameColor = gObjFirstWindowFramePresetRed[presetIndex].value | (gObjFirstWindowFramePresetGreen[presetIndex].value << 5) | (gObjFirstWindowFramePresetBlue[presetIndex].value << 10);
    window->base.frameAlpha = gObjFirstWindowFramePresetAlpha[presetIndex].value;
}
