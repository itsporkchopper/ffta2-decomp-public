#include "types.h"
typedef struct Obj Obj;
struct Obj { s32 pad0; Obj *next; s32 id; s32 type; };
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);
extern void Obj_ReleaseMessageWindowResources(Obj *o);
extern void Obj_ReleaseFramedWindowResources(Obj *o);
extern void Obj_ReleaseListResources(Obj *o);
extern void Obj_QueueClearedTransferBuffers(Obj *o);
extern void Obj_FreeSubBgCharacterTiles(Obj *o, s32 f);
extern void DList_RemoveAndFree(Obj *o, List *l);
extern void DList_Remove(Obj *o, List *l);
extern void ResourceHeap_Free(s32 a, Obj *o);
void Obj_DestroyById(s32 *p)
{
    Obj *o;
    if (*p == -1 || gObjManager.list == 0) {
        *p = -1;
        return;
    }
    o = Obj_FindById(*p);
    if (o == 0) return;
    switch (o->type) {
    case 0:
        Obj_ReleaseMessageWindowResources(o);
        DList_RemoveAndFree(o, gObjManager.list);
        break;
    case 1:
        Obj_ReleaseFramedWindowResources(o);
        DList_RemoveAndFree(o, gObjManager.list);
        break;
    case 2:
        Obj_ReleaseListResources(o);
        DList_RemoveAndFree(o, gObjManager.list);
        break;
    case 3:
        Obj_QueueClearedTransferBuffers(o);
        Obj_FreeSubBgCharacterTiles(o, 1);
        DList_Remove(o, gObjManager.list);
        ResourceHeap_Free(4, o);
        break;
    }
    gObjManager.list->n--;
    *p = -1;
}
