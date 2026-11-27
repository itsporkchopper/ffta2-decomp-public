#include "types.h"

typedef struct O {
    u8 pad0[0x38];
    u8 f38[8];
    u8 f40[8];
    u8 pad1[0x88 - 0x48];
    u8 f88[0x1d0 - 0x88];
    u8 *owner;
    struct O *next;
    u8 pad2[0x1e8 - 0x1d8];
    u16 h1e8;
    u8 pad3[0x214 - 0x1ea];
    void *f214;
    u8 pad4[0x228 - 0x218];
    u32 f228_pad : 5;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
} O;
typedef struct Reg { vu32 a; vu32 b; } Reg;
typedef struct Tab { O *tab[4]; } Tab;
extern O *gEfxInstancesByType[4];
extern struct { u8 pad[0x2a]; u16 h2a; u16 h2c; } gEfxResourceGroupsByType;
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentInstance;
extern void *gEfxCurrentResourceNodeListPointerStorage;
extern void *gEfxCurrentSequenceResourceTable;
extern void *gEfxCurrentTransformResourceTableSlot;
extern void *gEfxCurrentNodeResourceTableSlot;
extern void *gEfxCurrentElementResourceTableSlot;
extern void *gEfxCurrentTransformList;
extern void *gEfxCurrentSequenceSlots;
extern void *gEfxCurrentNodeContext;
extern void G3_MultMtx43(void *p);
extern void MTX_Scale43_(void *p, s32 a, s32 b, s32 c);
extern void Efx_CopyInstanceStateToContext(O *o);
extern void EfxNode_DrawAllThunk(void);

u32 Efx_DrawInstancesByType(s32 idx)
{
    O *n = gEfxInstancesByType[idx];
    O *nx;
    u8 *p;
    u8 buf[0x30];
    Reg *r = (Reg *)0x04000444;
    if (n == 0) return 0;
    if ((((gEfxResourceGroupsByType.h2a & gEfxResourceGroupsByType.h2c) >> (idx - 1)) & 1) == 0) return 0;
    goto test;
body:
    r->a = 0;
    nx = n->next;
    if (n->h1e8 != 0) goto next;
    if (n->b7 == 1) goto next;
    if (n->f214 != 0) G3_MultMtx43(n->f214);
    if (n->b5 != 1 && n->b6 != 1) goto glob;
    if (n->b5 == 1 && n->b6 == 1) {
        MTX_Scale43_(buf, -0x1000, -0x1000, 0x1000);
    } else if (n->b5 == 1) {
        MTX_Scale43_(buf, -0x1000, 0x1000, 0x1000);
    } else if (n->b6 == 1) {
        MTX_Scale43_(buf, 0x1000, -0x1000, 0x1000);
    }
    G3_MultMtx43(buf);
glob:
    p = n->owner;
    gEfxCurrentResourceNodeListPointerStorage = p + 0x10;
    gEfxCurrentTransformList = (u8 *)n + 0x38;
    gEfxCurrentResourceGroup = p;
    gEfxCurrentSequenceResourceTable = p + 0x1c;
    gEfxCurrentTransformResourceTableSlot = p + 0x220;
    gEfxCurrentNodeResourceTableSlot = p + 0x224;
    gEfxCurrentElementResourceTableSlot = p + 0x228;
    gEfxCurrentSequenceSlots = (u8 *)n + 0x40;
    gEfxCurrentInstance = n;
    gEfxCurrentNodeContext = (u8 *)n + 0x88;
    Efx_CopyInstanceStateToContext(n);
    EfxNode_DrawAllThunk();
next:
    n = nx;
    r->b = 1;
test:
    if (n != 0) goto body;
    return 1;
}
