#include "types.h"
extern s32 List_ContainsNode(s32 a, s32 b);
extern s32 List_Remove(s32 a, s32 b);
extern void Mem_Free(s32 a);
typedef struct { u8 pad[0x3c]; s32 f3c; s32 f40; s32 f44; } O;
void Battle_ReleaseUnitResultNode(O *o, s32 k)
{
    if (List_ContainsNode(o->f40, k) != 0) {
        o->f40 = List_Remove(o->f40, k);
    } else if (List_ContainsNode(o->f44, k) != 0) {
        o->f44 = List_Remove(o->f44, k);
    } else {
        o->f3c = List_Remove(o->f3c, k);
    }
    Mem_Free(k);
}
