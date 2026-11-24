#include "types.h"
typedef struct { u8 pad[0x150]; void *f150; } In;
typedef struct { u8 pad[0x10]; In *f10; } Q;
typedef struct { u8 pad[0x74]; Q *f74; } P;
typedef struct { u8 pad[0xc]; u32 fc; u8 pad2[0x54 - 0x10]; } El;
typedef struct { u8 pad[0x10]; P *f10; s16 f14; u8 pad2[6]; El e[1]; } S;
extern s32 List_FindByKey(void *, void *);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void UnitActorAfterimage_Destroy(S *s)
{
    u32 off;
    s32 i = 0;
    In *in = s->f10->f74->f10;
    goto cond;
body:
    off = i * 0x54;
    if (List_FindByKey(in->f150, (u8 *)s->e + off) != 0) {
        s->e[i].fc = 0;
        in->f150 = List_Remove(in->f150, (u8 *)s->e + off);
    }
    i++;
cond:
    if (i < s->f14) goto body;
    Mem_Free(s);
}
#pragma opt_strength_reduction reset
