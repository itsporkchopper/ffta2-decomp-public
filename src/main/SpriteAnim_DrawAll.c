#pragma opt_lifetimes off
#include "types.h"

typedef struct N { struct N *next; } N;
typedef struct {
    u8 pad[0x5fa4]; N *list; u32 f5fa8; u8 p1[8]; u32 f5fb4; u8 p2[0x10]; u32 f5fc8;
} S;

extern void *__alloca(u32 n);
extern s32 EventScript_IsQueueActive(void);
extern u32 SpriteAnim_Draw(N *n, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 SpriteAnim_DispatchPositionUpdate(N *n, u32 a, u32 b);
extern void MATH_QSort(void *base, u32 n, u32 size, void *cmp, u32 z);
extern s32 SpriteAnim_CompareProjectedDepth(void *a, void *b);

void SpriteAnim_DrawAll(S *s)
{
    u32 flags;
    s32 r9;
    s32 r8;
    N *n;
    u32 r5;
    r5 = 5;
    flags = s->f5fa8;
    r9 = (flags & 2) == 0;
    r8 = (flags & 8) == 0;
    if (EventScript_IsQueueActive() != 0) {
        r8 = 0;
    }
    if (r8 != 0) {
        n = s->list;
        goto c1;
b1:
        r5 = SpriteAnim_Draw(n, r5, r9, s->f5fb4, 1, s->f5fc8, r8);
        n = n->next;
c1:
        if (n != 0) goto b1;
    } else {
        N **arr = (N **)__alloca(0x120);
        s32 cnt = 0;
        n = s->list;
        goto c2;
b2:
        if (SpriteAnim_DispatchPositionUpdate(n, s->f5fb4, 1) != 0) {
            arr[cnt++] = n;
        }
        n = n->next;
c2:
        if (n != 0) goto b2;
        if (cnt != 0) {
            MATH_QSort(arr, cnt, 4, SpriteAnim_CompareProjectedDepth, 0);
        }
        cnt--;
        goto c3;
b3:
        r5 = SpriteAnim_Draw(arr[cnt], r5, r9, s->f5fb4, 1, s->f5fc8, r8);
        cnt--;
c3:
        if (cnt >= 0) goto b3;
    }
}
