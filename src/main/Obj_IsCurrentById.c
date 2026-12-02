#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


u32 Obj_IsCurrentById(s32 objectId){ ObjWindow *object = Obj_FindById(objectId); if (object != 0) { return object->isCurrent; } else { return 0; } }
