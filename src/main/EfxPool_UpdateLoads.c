#include "types.h"

typedef struct N {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 w0c;
    u32 w10;
    u8 b14;
    u8 b15;
    u8 lo16 : 4;
    u8 hi16 : 4;
    u8 b17;
    struct N *next;
    struct N *prev;
    u8 b20;
    u8 pad21[3];
    u32 w24;
} N;

typedef struct {
    N t[16];
    N *first;
    N *last;
    N *free;
    u32 cnt;
    u8 b290;
} G;

typedef struct {
    u8 pad[0xe4];
    u8 be4;
} D;

extern G gEfxPoolEntryAndLoadStatePrefix;
extern D gEfxMapHandleEntries;
extern s32 Efx_PollLoadRequest(u32);
extern u32 Efx_GetLoadSize(u32);
extern s32 GraphicsTransferQueue_HasNoPendingTransfersOrFrees(void);
extern s32 EfxPool_PollSoundArchiveLoads(N *);
extern void EfxPool_BeginResourceLoad(N *);
extern void EfxPool_ImportLoadedResource(N *);
extern u32 EfxPool_TryCompleteLoadCancellation(N *);

void EfxPool_UpdateLoads(void)
{
    N *n;
    N *next;

    n = gEfxPoolEntryAndLoadStatePrefix.first;
    goto cond;
body:
    {
        next = n->next;
        switch (n->lo16) {
        case 1:
            if (gEfxMapHandleEntries.be4 == 0 && gEfxPoolEntryAndLoadStatePrefix.b290 == 0) {
                EfxPool_BeginResourceLoad(n);
            }
            break;
        case 2:
            if (Efx_PollLoadRequest(n->w0c) != 0) {
                n->w10 = Efx_GetLoadSize(n->w0c);
                if (n->w10 == 0xc60) {
                    n->b20 = 1;
                }
                n->lo16 = 3;
            }
            break;
        case 3:
            EfxPool_ImportLoadedResource(n);
            break;
        case 4:
            EfxPool_TryCompleteLoadCancellation(n);
            break;
        case 8:
            if (GraphicsTransferQueue_HasNoPendingTransfersOrFrees() != 0) {
                if (EfxPool_PollSoundArchiveLoads(n) != 0) {
                    n->lo16 = 5;
                    gEfxPoolEntryAndLoadStatePrefix.b290 = 0;
                }
            }
            break;
        }
        n = next;
    }
cond:
    if (n != 0) goto body;
}
