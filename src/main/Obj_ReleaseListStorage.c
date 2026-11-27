#include "types.h"
typedef struct { u32 f0; void *list; void *cur; } G;
extern G gObjManager;
extern void Obj_DestroyAll(void);
extern void Mem_FreeThunk(void *p);
void Obj_ReleaseListStorage(void)
{
    if (gObjManager.list != 0) {
        Obj_DestroyAll();
        Mem_FreeThunk(gObjManager.list);
        gObjManager.list = 0;
    }
    if (gObjManager.cur != 0) gObjManager.cur = 0;
}
