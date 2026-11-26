#include "types.h"
typedef struct { u8 pad[0xc]; void (*fn)(s32); } W;
typedef struct { u8 pad0[2]; u16 h2; u8 pad4[2]; u16 h6; } A;
typedef struct { u8 pad[4]; s32 f4; s32 f8; } B;
extern u8 gBattleNaDirCursorPath[];
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_Open(void *p);
extern s32 FileEntry_GetSize(s32 h);
extern A *Mem_AllocHeap5(s32 n);
extern void FileEntry_StartRead(s32 a, A *b, s32 c);
extern s32 FileEntry_IsDone(s32 a);
extern void FileEntry_Close(s32 a);
extern void SpriteFrame_GetRuntimeSize(A *a);
extern B *Mem_AllocHeap6OrHeap5Tail(void);
extern s32 TextureHeap_Alloc(s32 a);
extern s32 PaletteHeap_Alloc(s32 a);
extern void SpriteFrame_InitRuntime(B *a, A *b, s32 c, s32 d);
extern s32 SpriteFrame_QueueTextureUpload(A *a, s32 b);
extern s32 SpriteFrame_QueuePaletteUpload(A *a, s32 b);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32 a, s32 b);
extern void Mem_Free(A *a);

#pragma opt_lifetimes off
void BattleVisual_LoadDirectionCursorFrame(B **out, W *w)
{
    s32 r6;
    s32 r7;
    B *r4;
    A *r5;
    s32 sz;
w1:
    if (FileEntry_HasFreeSlot() <= 0) {
        w->fn(1);
        goto w1;
    }
    r6 = FileEntry_Open(gBattleNaDirCursorPath);
    sz = FileEntry_GetSize(r6);
    r5 = Mem_AllocHeap5(sz);
    FileEntry_StartRead(r6, r5, sz);
w2:
    if (FileEntry_IsDone(r6) == 0) {
        w->fn(1);
        goto w2;
    }
    FileEntry_Close(r6);
    SpriteFrame_GetRuntimeSize(r5);
    r4 = Mem_AllocHeap6OrHeap5Tail();
    r6 = TextureHeap_Alloc(r5->h2 << 4);
    SpriteFrame_InitRuntime(r4, r5, r6, PaletteHeap_Alloc(r5->h6 << 4));
    goto c3;
b3:
    w->fn(1);
c3:
    if ((r6 = SpriteFrame_QueueTextureUpload(r5, r4->f4)) == 0) goto b3;
    goto c4;
b4:
    w->fn(1);
c4:
    if ((r7 = SpriteFrame_QueuePaletteUpload(r5, r4->f8)) == 0) goto b4;
    do {
        w->fn(1);
    } while (GraphicsTransferQueue_ContainsTransfer(r6, r4->f4) != 0 || GraphicsTransferQueue_ContainsTransfer(r7, r4->f8) != 0);
    Mem_Free(r5);
    *out = r4;
}
