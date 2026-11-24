#include "types.h"
typedef struct { u32 f0; void *list; void *cur; } G;
extern G gObjManager;
extern void func_02053188(void);
extern void Mem_FreeThunk(void *p);
void func_0205329c(void)
{
    if (gObjManager.list != 0) {
        func_02053188();
        Mem_FreeThunk(gObjManager.list);
        gObjManager.list = 0;
    }
    if (gObjManager.cur != 0) gObjManager.cur = 0;
}
