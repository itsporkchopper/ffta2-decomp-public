#include "obj_window.h"
extern ObjWindowManager gObjManager;
extern void Obj_DestroyAll(void);
extern void *Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void MI_CpuFill8(void *a, s32 b, s32 c);
void Obj_InitializeListStorage(void)
{
    gObjManager.objectList = 0;
    Obj_DestroyAll();
    gObjManager.objectList = Mem_AllocSigned(3, 0x64);
    MI_CpuFill8(gObjManager.objectList, 0, 0x64);
}
