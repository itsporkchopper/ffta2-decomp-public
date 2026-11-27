#include "types.h"
typedef struct Obj Obj;
struct Obj { s32 pad0; Obj *next; s32 id; s32 type; };
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern void Obj_ReleaseMessageWindowResources(Obj *o);
extern void Obj_ReleaseFramedWindowResources(Obj *o);
extern void Obj_ReleaseListResources(Obj *o);
extern void Obj_FreeSubBgCharacterTiles(Obj *o, s32 f);
extern void DList_RemoveAndFree(Obj *o, List *l);
extern void DList_Remove(Obj *o, List *l);
extern void ResourceHeap_Free(s32 a, Obj *o);
void Obj_DestroyAll(void)
{
    Obj *o;
    Obj *next;
    if (gObjManager.list == 0) return;
    o = gObjManager.list->head;
    goto cond;
body:
    next = o->next;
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
        Obj_FreeSubBgCharacterTiles(o, 0);
        DList_Remove(o, gObjManager.list);
        ResourceHeap_Free(4, o);
        break;
    }
    o = next;
    gObjManager.list->n--;
cond:
    if (o != 0) goto body;
}
