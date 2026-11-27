#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    s8 state;
    u8 pad1[2];
    u8 type;
    u32 f4;
    u8 pad8[8];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Ent;

extern u8 gFileEntryArchiveFile[];
extern s8 gFileEntryReadThreadStateAndPathHashSize;
extern u8 gFileEntryQueue[];
extern Ent gFileEntries[];
extern s32 gFileEntryReadChunkSize;

extern void FS_SeekFile(u8 *o, u32 a, u32 b);
extern void FS_ReadFile(u8 *o, u32 a, u32 b);
extern void AudioStream_YieldToThread(void);
extern void MI_UncompressLZ8(u32 a, u32 b);
extern void MI_UncompressRL8(u32 a, u32 b);
extern void MI_UncompressHuffman(u32 a, u32 b);
extern void CallbackQueue_YieldToWorkers(void);

void FileEntry_ReadThreadMain(void)
{
    s32 i;
    Ent *e;
    s32 src;
    s32 rem;
    s32 n;
    u8 *o;
top:
    i = 0;
    goto cond;
body:
    if (gFileEntryQueue[i] == 0xff) goto next;
    e = &gFileEntries[gFileEntryQueue[i]];
    if (e->state != 2) goto next;
    gFileEntryQueue[i] = 0xff;
    if (e->type == 0) {
        src = e->f10;
    } else {
        src = e->f1c;
    }
    rem = e->f18;
    o = gFileEntryArchiveFile;
    FS_SeekFile(o, e->f4 + e->f14, 0);
    for (;;) {
        gFileEntryReadThreadStateAndPathHashSize = 1;
        n = gFileEntryReadChunkSize;
        if (rem > n) {
            rem -= n;
        } else {
            n = rem;
            rem = 0;
        }
        FS_ReadFile(o, src, n);
        if (gFileEntryReadThreadStateAndPathHashSize == 2) {
            gFileEntryReadThreadStateAndPathHashSize = 0;
            AudioStream_YieldToThread();
        }
        gFileEntryReadThreadStateAndPathHashSize = 0;
        if (rem <= 0) {
            break;
        }
        src += n;
    }
    if (e->type != 0) {
        switch (e->type) {
        case 0:
            break;
        case 1:
            MI_UncompressLZ8(e->f1c, e->f10);
            break;
        case 2:
            MI_UncompressRL8(e->f1c, e->f10);
            break;
        case 3:
        case 4:
            MI_UncompressHuffman(e->f1c, e->f10);
            break;
        case 5:
        case 6:
        case 7:
            break;
        case 8:
            switch (*(u32 *)e->f1c & 0xf0) {
            case 0x10:
                MI_UncompressLZ8(e->f1c, e->f10);
                break;
            case 0x20:
                MI_UncompressHuffman(e->f1c, e->f10);
                break;
            case 0x30:
                MI_UncompressRL8(e->f1c, e->f10);
                break;
            }
            break;
        }
    }
    e->state = 3;
next:
    i++;
cond:
    if (i < 0x60) goto body;
    CallbackQueue_YieldToWorkers();
    goto top;
}
