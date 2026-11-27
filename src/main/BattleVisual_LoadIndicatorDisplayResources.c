#include "types.h"

typedef struct { u16 h0, h2, h4, h6; } D;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } CB;
typedef struct {
    u8 pad[0x6d0];
    D *f6d0;
    D *f6d4;
    s32 f6d8, f6dc;
    s32 f6e0, f6e4, f6e8;
} S;

extern const char gBattleVisualIndicatorResourcePathFormatStorage[];
extern const s32 gBattleVisualIndicatorResourceNames[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *buf, const char *fmt, s32 a, s32 b);
extern s32 File_OpenForRead(char *name, u32 *sz, CB *c);
extern s32 Mem_AllocHeap5Tail(u32 sz);
extern void FileEntry_StartRead(s32 a, s32 b, u32 c);
extern s32 FileEntry_PollAndCloseArray(s32 *a, s32 n);
extern s32 Heap_AllocById(s32 a, s32 b);
extern void Graphics_QueueDisplayTextureUpload(D *a, s32 b);
extern void Graphics_QueueDisplayPaletteUpload(D *a, s32 b);
extern s32 BattleVisual_AcquireDisplayResource(S *s, s32 b);

s32 BattleVisual_LoadIndicatorDisplayResources(S *s, CB *c)
{
    u32 v;
    s32 h[8];
    char buf[0x30];
    s32 i;
    s32 x;

    MI_CpuFill8(s, 0, 0x6ec);
    i = 0;
    goto cond;
body:
    OS_SPrintf(buf, gBattleVisualIndicatorResourcePathFormatStorage, Language_GetResourceCode(), gBattleVisualIndicatorResourceNames[i]);
    h[i] = File_OpenForRead(buf, &v, c);
    x = Mem_AllocHeap5Tail(v);
    FileEntry_StartRead(h[i], x, v);
    ((s32 *)((u8 *)s + 0x6bc))[i] = x;
    i++;
cond:
    if (i < 8) goto body;
    for (;;) {
        if (FileEntry_PollAndCloseArray(h, 8) != 0) break;
        c->cb(1);
    }
    v = s->f6d0->h2 << 4;
    s->f6e0 = Heap_AllocById(8, v);
    Graphics_QueueDisplayTextureUpload(s->f6d0, s->f6e0);
    v = s->f6d0->h6 << 4;
    s->f6e4 = Heap_AllocById(9, v);
    Graphics_QueueDisplayPaletteUpload(s->f6d0, s->f6e4);
    v = s->f6d4->h6 << 4;
    s->f6e8 = Heap_AllocById(9, v);
    Graphics_QueueDisplayPaletteUpload(s->f6d4, s->f6e8);
    return BattleVisual_AcquireDisplayResource(s, 0x54);
}
