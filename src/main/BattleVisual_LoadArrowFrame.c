#pragma opt_propagation off
#include "types.h"
typedef struct { u32 f0; void *f4; } P;
typedef struct { u8 b[27]; } S27;
typedef struct { u16 f0; u16 pad; P *f4; } O;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const S27 gBattleArrowCardPath;
extern const char gBattleArrowPathFmt[];
extern void MI_CpuFill8(void *, u32, u32);
extern s32 FileEntry_HasFreeSlot(void);
extern void OS_SPrintf(char *, const char *, s32);
extern void *FileEntry_Open(char *);
extern u32 FileEntry_GetSize(void *);
extern u16 *Mem_AllocHeap5(u32);
extern void FileEntry_StartRead(void *, void *, u32);
extern s32 FileEntry_IsDone(void *);
extern void FileEntry_Close(void *);
extern u32 SpriteFrame_GetRuntimeSize(void *);
extern P *Mem_AllocHeap6OrHeap5Tail(u32);
extern u32 TextureHeap_Alloc(u32);
extern void SpriteFrame_InitRuntime(P *, void *, u32, u32);
extern void *SpriteFrame_QueueTextureUpload(void *, void *);
extern s32 GraphicsTransferQueue_ContainsTransfer(void *, void *);
extern void Mem_Free(void *);
void BattleVisual_LoadArrowFrame(O *o, s32 b, T *t, u32 d)
{
    char buf[0x104];
    void *h;
    u32 n;
    u16 *r4;
    void *r9;
    MI_CpuFill8(o, 0, 0x148);
    while (FileEntry_HasFreeSlot() <= 0) ;
    if (b < 0) {
        S27 *dst = (S27 *)buf; const S27 *src = &gBattleArrowCardPath; *dst = *src;
    } else {
        OS_SPrintf(buf, gBattleArrowPathFmt, b + 1);
    }
    h = FileEntry_Open(buf);
    n = FileEntry_GetSize(h);
    r4 = Mem_AllocHeap5(n);
    FileEntry_StartRead(h, r4, n);
    for (;;) {
        if (FileEntry_IsDone(h) != 0) break;
        t->f0c(1);
    }
    FileEntry_Close(h);
    n = SpriteFrame_GetRuntimeSize(r4);
    o->f4 = Mem_AllocHeap6OrHeap5Tail(n);
    SpriteFrame_InitRuntime(o->f4, r4, TextureHeap_Alloc(r4[1] << 4), d);
    goto c1;
b1:
    t->f0c(1);
c1:
    r9 = SpriteFrame_QueueTextureUpload(r4, o->f4->f4);
    if (r9 == 0) goto b1;
b2:
    t->f0c(1);
    if (GraphicsTransferQueue_ContainsTransfer(r9, o->f4->f4) != 0) goto b2;
    Mem_Free(r4);
    if (b < 0) o->f0 = 2;
    else o->f0 = 1;
}
