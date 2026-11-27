#include "types.h"
typedef struct {
    u8 p0[0x370];
    u8 n0;
    u8 n1;
    u8 p1[0x37c - 0x372];
    u16 h[1];
} O;
typedef struct { u8 p[0x388]; s32 m; } M;
extern void *Mem_AllocByCategory(u32 a, s32 b);
extern void MI_CpuFill8(void *a, s32 b, u32 c);
extern void TransferQueue_PushAndFree(s32 a, u32 b, void *c, u32 d);
extern void SubBgChar_FreeTiles(s32 a, u32 b);
void Obj_FreeSubBgCharacterTiles(O *o, s32 flag)
{
    s32 i;
    s32 k;
    void *t;
    i = 0;
    goto cond;
body:
    {
        if (flag != 0) {
            t = Mem_AllocByCategory(o->n0 << 5, 0);
            MI_CpuFill8(t, 0, o->n0 << 5);
            switch (((M *)o)->m) {
            case 0: k = 0x14; break;
            case 1: k = 0x15; break;
            case 2: k = 0x16; break;
            case 3: k = 0x17; break;
            }
            TransferQueue_PushAndFree(k, o->h[i] << 5, t, o->n0 << 5);
        }
        SubBgChar_FreeTiles(((M *)o)->m, o->h[i]);
    }
    i++;
cond:
    if (i < o->n1) goto body;
}
