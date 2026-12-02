#include "obj_window.h"

extern void Sound_PlayMenuEffect(int);
void Obj_RequestOpen(ObjWindow *object)
{
    object->lifecycleState = 1;
    object->statusCode = 1;
    if (object->openSoundSuppressed == 0) Sound_PlayMenuEffect(12);
}
