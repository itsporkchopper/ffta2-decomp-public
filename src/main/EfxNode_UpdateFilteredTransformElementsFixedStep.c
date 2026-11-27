#include "types.h"

typedef struct E { u8 pad[0x223]; u8 k; u8 pad2[2]; u16 h; } E;
typedef struct X { u8 pad[0x9e]; u8 b9e; u8 pad2[0xe8 - 0x9f]; u8 be8; } X;
typedef struct Y { u8 pad[0xe0]; X *x; } Y;
typedef struct Z { u8 pad[0x44]; u8 b44; } Z;
typedef struct L { struct L *prev; struct L *next; u8 pad[8]; s32 id; u8 pad2[0xec - 0x14]; E *e; Z *z; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;
extern L *gEfxCurrentNode;
extern Y *EfxTransform_Find(s32 id, s32 h);
extern void EfxNode_UpdateElementsFixedStep(L *l);

void EfxNode_UpdateFilteredTransformElementsFixedStep(void)
{
    L *l = gEfxCurrentNodeContext->head;
    L *nx;
    Y *y;
    X *x;
    goto c;
b:
    nx = l->next;
    if (l->e->k == 2) {
        y = EfxTransform_Find(l->id, l->e->h);
        if (y != 0) {
            x = y->x;
            if (x->b9e == 0 && (x->be8 == 0xb || x->be8 == 0x12) && l->z->b44 == 0x40) {
                gEfxCurrentNode = l;
                EfxNode_UpdateElementsFixedStep(l);
            }
        }
    }
    l = nx;
c:
    if (l != 0) goto b;
}
