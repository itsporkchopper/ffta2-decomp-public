#include "types.h"

typedef struct { u8 pad[8]; u8 *f8; void (*fc)(s32); } A;
typedef struct { u8 pad[2]; u16 f2; u8 pad2[2]; u16 f6; } Q;
extern u8 gBattleNaBinDropItemPath[];
extern void Mem_AllocHeap5Tail(void);
extern void DropItemRenderer_DrawTask(void);
extern Q *File_ReadWithAllocator(void *, s32 *, void *, void *);
extern s32 SpriteFrame_GetRuntimeSize(void);
extern s32 Mem_AllocHeap5(void);
extern s32 TextureHeap_Alloc(s32);
extern s32 PaletteHeap_Alloc(s32);
extern void SpriteFrame_InitRuntime(s32, Q *, s32, s32);
extern s32 SpriteFrame_QueueTextureUpload(Q *, s32);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32, s32);
extern s32 SpriteFrame_QueuePaletteUpload(Q *, s32);
extern void Mem_Free(Q *);
extern u8 *Task_Create(s32, void *, s32, s32);

void DropItemRenderer_LoadTask(A *a)
{
    s32 sp;
    s32 z;
    s32 h;
    s32 x;
    s32 y;
    u8 *o;
    Q *q;
    o = a->f8;
    q = File_ReadWithAllocator(gBattleNaBinDropItemPath, &sp, a, (void *)Mem_AllocHeap5Tail);
    if (q == 0) {
        *(s32 *)(o + 0xe0) = -1;
        return;
    }
    SpriteFrame_GetRuntimeSize();
    h = Mem_AllocHeap5();
    x = TextureHeap_Alloc(q->f2 << 4);
    y = PaletteHeap_Alloc(q->f6 << 4);
    SpriteFrame_InitRuntime(h, q, x, y);
    goto c1;
b1: a->fc(1);
c1: if ((z = SpriteFrame_QueueTextureUpload(q, x)) == 0) goto b1;
    goto c2;
b2: a->fc(1);
c2: if (GraphicsTransferQueue_ContainsTransfer(z, x) != 0) goto b2;
    goto c3;
b3: a->fc(1);
c3: if ((x = SpriteFrame_QueuePaletteUpload(q, y)) == 0) goto b3;
    goto c4;
b4: a->fc(1);
c4: if (GraphicsTransferQueue_ContainsTransfer(x, y) != 0) goto b4;
    Mem_Free(q);
    a->fc(1);
    *(s32 *)(o + 0xe0) = h;
    {
        u8 *r = Task_Create(6, (void *)DropItemRenderer_DrawTask, 0, 0xb5);
        *(u8 **)(o + 0xe4) = r;
        *(u8 **)(r + 8) = o;
    }
}
