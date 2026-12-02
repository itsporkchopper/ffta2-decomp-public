#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

typedef struct { u16 a, b, c, d; } R;
typedef struct { u16 a, b; } Pt;
void Obj_GetRectById(s32 objectId, R *rectOut)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0 || rectOut == 0) return;
    *(Pt *)rectOut = *(Pt *)&object->x;
    ((Pt *)rectOut)[1] = *(Pt *)&object->width;
}
