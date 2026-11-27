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
extern void Mem_FreeThunk(void *);
extern void Oam_ReleaseEffectStagingThunk(void);

void Graphics_ReleaseCommandContext(void) {
    if (gGraphicsCommandContext != NULL) {
        if (gGraphicsCommandContext->f0 != 0) {
            Mem_FreeThunk((void *)gGraphicsCommandContext->f0);
        }
        if (gGraphicsCommandContext->a != NULL) {
            Mem_FreeThunk(gGraphicsCommandContext->a);
        }
        if (gGraphicsCommandContext->b != NULL) {
            Mem_FreeThunk(gGraphicsCommandContext->b);
        }
        Mem_FreeThunk(gGraphicsCommandContext);
    }
    Oam_ReleaseEffectStagingThunk();
}
