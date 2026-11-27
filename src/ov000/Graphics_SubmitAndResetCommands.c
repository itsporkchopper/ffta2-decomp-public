#include "types.h"

typedef struct { u32 a, b, c, type; } ElemB;
typedef struct { u32 a, b, c; } ElemA;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    ElemA *a;
    u32 capA;
    u32 na;
    ElemB *b;
    u32 capB;
    u32 nb;
} Ctx;
extern Ctx *gGraphicsCommandContext;
extern void Graphics_SortAndSubmitCommandLists(void);
extern void G3X_SetToonTable(void *);
extern void Oam_QueueEffectBufferAndSwap(void);
extern u8 gGraphicsToonTable[];

void Graphics_SubmitAndResetCommands(s32 x) {
    Graphics_SortAndSubmitCommandLists();
    G3X_SetToonTable(gGraphicsToonTable);
    if (x != 0) {
        *(vu32 *)0x4000540 = 1;
    }
    Oam_QueueEffectBufferAndSwap();
    gGraphicsCommandContext->f8 = gGraphicsCommandContext->f0;
    gGraphicsCommandContext->na = 0;
    gGraphicsCommandContext->nb = 0;
}
