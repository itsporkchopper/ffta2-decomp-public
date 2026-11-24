#include "types.h"
typedef struct { u16 a, b, c; } Pt;
typedef struct N {
    struct N *next;
    u8 pad4[0xc];
    s16 x, y, z;
    s16 px, py, pz;
    s16 f1c, f1e, f20;
    u32 f24, f28;
    s16 f2c;
    u8 b2e;
} N;
typedef struct { u8 pad[0xe0]; s32 h; u32 pad2; N *list; } S;
typedef struct { u8 pad[8]; S *s; } O;
extern void Map_ProjectWorldPositionVector(void *a, void *b);
extern s32 func_0208fb5c(void *a);
extern s32 func_ov000_01ffcf68(void);
extern void SpriteFrame_DrawTransformed(s32 h, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h2, s32 i, s32 j, s32 k, s32 l, s32 m, s32 n, s32 o, s32 p);
void DropItemRenderer_DrawTask(O *o)
{
    S *s = o->s;
    N *n = s->list;
    goto cond;
body:
    {
        if (n->x != n->px || n->y != n->py || n->z != n->pz) {
            *(Pt *)&n->px = *(Pt *)&n->x;
            Map_ProjectWorldPositionVector(&n->f1c, &n->x);
            n->f20 += func_0208fb5c(&n->x);
        }
        SpriteFrame_DrawTransformed(s->h, 0, n->f1c, n->f1e, n->f20, n->f24, n->f28, 1, 0, func_ov000_01ffcf68(), n->b2e, 0, 0, 0, -3, 0x7fff, n->f2c);
        n = n->next;
    }
cond:
    if (n != 0) goto body;
}
