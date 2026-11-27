#pragma opt_lifetimes off
#include "types.h"
typedef struct M { struct M *next; u32 f4; u32 f8; s32 fc; u8 f10, f11; u16 f12; s16 f14; u8 f16; u8 p17; u16 f18, f1a, f1c; } M;
typedef struct N { struct N *next; u8 p[8]; s32 fc; u32 f10; float f14; float f18; float f1c; } N;
typedef struct { u8 p[0x20]; s16 f20, f22, f24; u8 p26[0xa]; u8 f30; } E;
typedef struct { u8 p[0x6ac]; N *f6ac; M *f6b0; M *f6b4; u8 p2[0x26]; s16 h6de; } G;
extern u32 BattleVisual_FindUnusedDisplayInstanceSlot(G *);
extern void *BattleVisual_FindActiveNumericDisplayByKey(G *, u32);
extern void *BattleVisual_FindActiveNegativeKindDisplayByKey(G *, u32);
extern void BattleVisual_CalculateDisplayOverlapOffset(G *, void *, u32, s16 *);
extern E *BattleVisual_CreateNumericDisplayInstance(G *, u32, u32, u32);
extern BOOL BattleVisual_CreatePositionedResourceDisplay(G *, u32, void *, u32);
extern M *List_Remove(M *, M *);
typedef struct { u16 a, b; } Pt;
void BattleVisual_ProcessIndicatorQueues(G *g)
{
    s16 off[3];
    u32 zero;
    u32 z2;
    u32 one;
    s16 *po;
    M *m;
    E *e;
    float acc;
    float t;
    float x;
    N *p;
    zero = 0;
    m = g->f6b0;
    po = off;
    one = 1;
    goto c0;
b0:
    if (BattleVisual_FindUnusedDisplayInstanceSlot(g) != 0) {
        if (BattleVisual_FindActiveNumericDisplayByKey(g, m->f16) == 0) {
            BattleVisual_CalculateDisplayOverlapOffset(g, &m->f18, m->f16, po);
            e = BattleVisual_CreateNumericDisplayInstance(g, m->f12, (m->f10 == 1) ? one : zero, m->f11);
            if (e != 0) {
                e->f30 = m->f16;
                *(Pt *)&e->f20 = *(Pt *)&m->f18;
                e->f24 = m->f1c;
                e->f20 = e->f20 + off[0];
                e->f22 = e->f22 + off[1];
                m->f8 = 0;
                g->f6b0 = List_Remove(g->f6b0, m);
            }
        }
    }
    m = m->next;
c0:
    if (m != 0) goto b0;
    if (g->h6de > 0) g->h6de = g->h6de - 1;
    if (g->f6b4 == 0) g->h6de = 0;
    zero = 0;
    m = g->f6b4;
    goto c1;
b1:
    {
        M *nx = m->next;
        if (m->f14 > 0) {
            m->f14 = m->f14 - 1;
        } else if ((m->fc >= 2 && g->h6de > 0)) {
        } else if (BattleVisual_FindActiveNegativeKindDisplayByKey(g, m->f16) != 0) {
        } else if (BattleVisual_CreatePositionedResourceDisplay(g, m->f10, &m->f18, m->f16) != 0) {
            m->f8 = zero;
            g->f6b4 = List_Remove(g->f6b4, m);
            if (m->fc >= 2) {
                if (m->next != 0) {
                    if (m->next->f16 == m->f16) g->h6de = 30;
                }
            }
        }
        m = nx;
    }
c1:
    if (m != 0) goto b1;
    p = g->f6ac;
    acc = 0.0f;
    goto c2;
b2:
    if (p->f14 < p->f18) {
        if (p->fc != 3 && p->fc != 6) {
            if (p->fc >= 2) t = 0.016666668f + 0.07083334f * (acc / 2.0f);
            else t = 0.016666668f + 0.033333335f * (acc / 2.0f);
            if (t > p->f1c) {
                x = (t - p->f1c) / 4.0f;
                if (x < 0.0016666667f) x = 0.0016666667f;
                p->f1c = p->f1c + x;
                if (t < p->f1c) p->f1c = t;
            }
            acc += 1.0f;
        }
    }
    p = p->next;
c2:
    if (p != 0) goto b2;
}
