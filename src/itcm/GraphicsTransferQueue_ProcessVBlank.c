#include "types.h"
typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u8 idx : 6;
    u8 flag : 1;
    u8 pad[3];
} E;
typedef struct {
    E ent[0x80];
    u32 total;
    u8 size;
    u8 head;
    u8 tail;
    u8 count;
} R;
typedef struct {
    R ra;
    R rb;
    u32 arr[0x80];
    u16 n;
    u8 pending;
    u8 pad1;
    u8 buf[0x10];
    s16 s24;
    s16 s26;
    s16 s28;
    s16 s2a;
} G;
extern G *gGraphicsTransferState;
extern E *GraphicsTransferQueue_GetReadEntry(R *r);
extern s32 GraphicsTransferQueue_PopReadEntry(R *r);
extern void GraphicsTransfer_ExecuteEntry(E *e);
extern void G2x_SetBGyAffine_(u32 a, void *b, s32 c, s32 d, s32 e, s32 f);
#define VCOUNT (*(volatile u16 *)0x4000006)
#pragma opt_lifetimes off
void GraphicsTransferQueue_ProcessVBlank(void)
{
    s32 v;
    E *e;
    R *rb;
    G *g;
    g = gGraphicsTransferState;
    if (g == 0) {
        return;
    }
    rb = &g->rb;
    v = VCOUNT;
    if (v < 0xbf) {
        return;
    }
    if (rb->count != 0) {
        e = GraphicsTransferQueue_GetReadEntry(rb);
        goto cond1;
body1:
        if (e->c != 0) {
            GraphicsTransfer_ExecuteEntry(e);
        }
        rb->total -= e->c;
        e = GraphicsTransferQueue_GetReadEntry(rb);
        v = VCOUNT;
        if (v > 0xd1) {
            return;
        }
        if (v < 0xbf) {
            return;
        }
cond1:
        if (GraphicsTransferQueue_PopReadEntry(rb) != 0) goto body1;
    }
    if (g->ra.count != 0) {
        e = GraphicsTransferQueue_GetReadEntry(&g->ra);
        goto cond2;
body2:
        if (e->c != 0) {
            GraphicsTransfer_ExecuteEntry(e);
        }
        g->ra.total -= e->c;
        if (e->flag == 1) {
            gGraphicsTransferState->arr[gGraphicsTransferState->n] = e->a;
            gGraphicsTransferState->n++;
        }
        e = GraphicsTransferQueue_GetReadEntry(&g->ra);
        v = VCOUNT;
        if (v > 0xd1) {
            return;
        }
        if (v < 0xbf) {
            return;
        }
cond2:
        if (GraphicsTransferQueue_PopReadEntry(&g->ra) != 0) goto body2;
    }
    g = gGraphicsTransferState;
    if (g->pending != 1) {
        return;
    }
    G2x_SetBGyAffine_(0x4000030, g->buf, g->s24, g->s26, g->s28, g->s2a);
    gGraphicsTransferState->pending = 0;
}
