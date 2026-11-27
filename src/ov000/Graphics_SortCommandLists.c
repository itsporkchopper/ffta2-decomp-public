#include "types.h"

typedef struct {
    u32 pad0[3];
    void *a;
    u32 pad1;
    u32 na;
    void *b;
    u32 pad2;
    u32 nb;
} Ctx;

extern Ctx *gGraphicsCommandContext;
extern void MATH_QSort(void *base, u32 n, u32 size, void *cmp, void *buf);
extern s32 Graphics_CompareCommandSortKeysDescending(s32 *a, s32 *b);
extern s32 Graphics_CompareCommandSortKeysAscending(s32 *a, s32 *b);

void Graphics_SortCommandLists(void) {
    u8 buf[0x40];
    MATH_QSort(gGraphicsCommandContext->a, gGraphicsCommandContext->na, 0xc, Graphics_CompareCommandSortKeysDescending, buf);
    MATH_QSort(gGraphicsCommandContext->b, gGraphicsCommandContext->nb, 0x10, Graphics_CompareCommandSortKeysAscending, buf);
}
