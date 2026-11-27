#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
typedef struct E { struct E *next; struct E *prev; u8 pad[8]; u8 kind; u8 val; u16 fl; u16 arg; } E;
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 Unit_ResolveSpriteResource(s32 a, s32 b);
extern s32 SpriteAnim_ResourceDisablesDirectionFlips(s32 v);
extern s32 UnitActor_GetDirection(u8 *a);
extern u16 UnitActor_GetAnimationIdOrNone(u8 *a);
extern s32 UnitActor_IsAnimationPaused(u8 *a);
extern s32 UnitActor_IsAnimationLooping(u8 *a);
extern E *UnitActor_EnqueueCommand(u8 *a, u8 *b);
extern s32 Direction_FindCycleIndex(s32 a, s32 b, s32 c);
extern s32 abs(s32 a);
extern s32 Direction_WrapCycleIndex(s32 a);
extern u8 gDirectionCycle[];

s32 UnitActor_QueueTurnByUnit(s32 a, s32 b, u16 c)
{
    u8 *h;
    E *n;
    u16 r6;
    s32 r9;
    s32 r10;
    s32 p;
    s32 last;
    s32 step;
    s32 q;

    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return 0;
    if (SpriteAnim_ResourceDisablesDirectionFlips(Unit_ResolveSpriteResource(a, 0)) != 0) return 0;
    if (b == UnitActor_GetDirection(h)) return 0;
    r6 = UnitActor_GetAnimationIdOrNone(h);
    n = *(E **)(h + 0xc4);
    if (n == 0) {
        r9 = UnitActor_IsAnimationPaused(h);
        r10 = UnitActor_IsAnimationLooping(h);
    } else {
        goto c1;
    b1:
        n = n->next;
    c1:
        if (n->next != 0) goto b1;
        for (;;) {
            if (n == 0) {
                r9 = UnitActor_IsAnimationPaused(h);
                r10 = UnitActor_IsAnimationLooping(h);
                break;
            }
            if (n->kind == 0 || n->kind == 4) {
                u16 f = n->fl;
                r6 = n->arg;
                r9 = (f & 2) != 0;
                r10 = (f & 4) != 0;
                break;
            }
            n = n->prev;
        }
    }
    if (c == 0) {
        n = UnitActor_EnqueueCommand(Battle_GetContext() + 0x1b8 + 0x9c00, h);
        n->kind = 0;
        n->arg = r6;
        n->fl = (u8)((r9 ? 2 : 0) | 1 | (r10 ? 4 : 0));
        n->val = b;
    } else {
        p = Direction_FindCycleIndex(0, UnitActor_GetDirection(h), 1);
        last = Direction_FindCycleIndex(p, b, 1);
        q = Direction_FindCycleIndex(p, b, -1);
        step = abs(last - p);
        if (step < abs(q - p)) {
            step = 1;
        } else {
            step = -1;
            last = q;
        }
        q = p + step;
        for (;;) {
            n = UnitActor_EnqueueCommand(Battle_GetContext() + 0x1b8 + 0x9c00, h);
            n->kind = 0;
            n->arg = r6;
            n->fl = (u8)((r9 ? 2 : 0) | 1 | (r10 == 0 ? 0 : 4));
            n->val = gDirectionCycle[Direction_WrapCycleIndex(q)];
            if (q == last) break;
            n = UnitActor_EnqueueCommand(Battle_GetContext() + 0x1b8 + 0x9c00, h);
            n->kind = 5;
            n->arg = c;
            n->fl = (u8)((r9 ? 2 : 0) | 1 | (r10 ? 4 : 0));
            q += step;
        }
    }
    return 1;
}
