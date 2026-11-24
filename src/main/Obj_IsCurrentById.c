#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad[0x270]; u32 : 4; u32 b4 : 1; };
u32 Obj_IsCurrentById(s32 id){ Obj *o = Obj_FindById(id); if (o != 0) { return o->b4; } else { return 0; } }
