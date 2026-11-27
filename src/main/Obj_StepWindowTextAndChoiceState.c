#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct {
    u8 p0[0xc]; s32 fc; u8 p1[0x18c]; s32 f19c; u8 p2[4]; s32 f1a4;
    u8 p3[0xc8]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1; u32 b10 : 1;
} O;

typedef struct { s32 type; s16 f4; u8 f6; u8 f7; } E;
typedef struct { u32 b0 : 1; } F;
typedef struct { u8 n; u8 pa; u8 sel; u8 pb; s16 s4; s16 s6; s16 h[4]; F fl[4]; } Q;
typedef struct M M;
struct M {
    O *ow; s32 f4; s32 f8; s32 fc; s32 f10; s32 state; s32 timer; s32 f1c;
    u8 count; u8 p21[3];
    E ent[16];
    u8 n; u8 pa; u8 sel; u8 pb; s16 s4; s16 s6; s16 h[4]; F fl[4];
    s32 (*cbc4)(O *); s32 (*cbc8)(O *); s32 (*cbcc)(O *); s32 (*cbd0)(O *, s32);
    s32 (*cbd4)(O *, u32, u32); s32 (*cbd8)(O *);
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1;
};

extern struct { u8 a; u8 pad; u16 b; } gObjTimedTextPauseEntryIndex;
extern u32 Pad_GetPressed(void);
extern void Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *x, u8 *y);
extern s32 HitRects_HasOtherHitAt(s32 a, u32 x, u32 y);
extern s32 HitRects_FindAt(s32 h, u32 x, u32 y, s32 z);
extern void Sound_PlayMenuEffect(s32 n);
extern void Obj_SetCurrentById(s32 n);
extern void HitRects_Register(s32 h);
extern void HitRects_Unregister(s32 h);
extern void Obj_SetTimedTextPauseFlag(O *o, s32 v);
extern s32 Text_GetWindowResumeRequest(void);
extern void Text_SetWindowResumeRequest(s32 v);

s32 Obj_StepWindowTextAndChoiceState(M *pp)
{
    //DECL
    u8 xy[2];
    s32 fl;
    s32 i;
    O *ow;
    s32 b;
    u32 k;
    s32 r;
    u32 t;
    M *p = pp;
    s32 a;
    E *e;
    Q *q;
//ENDDECL
    a = 0;
    b = a;
    fl = 0;
    ow = p->ow;
    k = Pad_GetPressed();
    Pad_GetRepeat();
    t = Touch_GetFlags();
    if (p->state != 7 && p->b4 == 0 && (t & 4)) {
        if (Touch_GetPos(&xy[1], &xy[0]) != 0) {
            if (HitRects_HasOtherHitAt(a, xy[1], xy[0]) == 0) k = 1;
        }
    }
    if ((k & 1) || (p->b3 == 1 && (k & 2))) a = 1;
    if (p->b1 != 0) { a = 0; b = a; }
    switch (p->state) {
    case 0:
        if (p->timer == -1) return 0;
        p->timer--;
        if (p->timer > 0) break;
        p->timer = -1;
        p->state = 1;
        p->cbd0(p->ow, 1);
        break;
    case 1:
    l1:
        i = 0;
        goto c1;
    b1:
        e = &p->ent[i];
        switch (e->type) {
        case 6:
            if (e->f4 != 0 && p->cbd4(p->ow, e->f6, e->f7) != 0) {
                p->state = 5;
                p->timer = e->f4;
                e->f4 = 0;
                Obj_SetTimedTextPauseFlag(ow, 1);
                gObjTimedTextPauseEntryIndex.a = i;
                goto done;
            }
            break;
        case 14:
            if (e->f4 != 0xff && p->cbd4(p->ow, e->f6, e->f7) != 0) {
                Sound_PlayMenuEffect(e->f4 + 0x11);
                e->f4 = 0xff;
            }
            break;
        case 9:
            if (e->f4 != 0xff && p->cbd4(p->ow, e->f6, e->f7) != 0) {
                p->state = 8;
                e->f4 = 0xff;
                goto s8;
            }
            break;
        }
        i++;
    c1:
        if (i < p->count) goto b1;
        if ((a != 0 || b != 0) && p->cbd8 != 0) p->cbd8(p->ow);
        if (p->cbcc(p->ow) != 0) {
            p->state = 2;
            if (p->f10 == 0) {
                if (fl == 0) p->timer = 0x3c;
                else p->timer = 1;
            }
        }
        break;
    case 2:
        if (p->n != 0) {
            p->state = 7;
            p->sel = p->pa;
            Obj_SetCurrentById(*(s32 *)((u8 *)ow + 8));
            if (ow->f19c != 0) HitRects_Register(ow->f19c);
            p->s4 = p->sel;
            p->s6 = p->sel;
            break;
        }
        if (ow->fc == 1 && ((F *)((u8 *)p->ow + 0x38c))->b0 == 0) {
            p->timer = 0;
            break;
        }
        switch (p->f10) {
        case 0:
            p->timer--;
            if (p->timer != 0) break;
            p->timer = -1;
            p->cbc4(p->ow);
            p->state = 3;
            break;
        case 1:
            if (a == 0 && b == 0) break;
            p->cbc4(p->ow);
            p->state = 3;
            break;
        case 2:
            if (a == 0) break;
            p->cbc4(p->ow);
            p->state = 3;
            break;
        }
        break;
    case 3:
        if (p->f8 == 0) {
            p->state = 4;
            break;
        }
        p->cbc8(p->ow);
        p->timer = 10;
        p->state = 0;
        break;
    case 4:
        return 1;
    case 5:
        p->timer--;
        if (p->timer != 0) break;
        p->timer = -1;
        p->state = 1;
        Obj_SetTimedTextPauseFlag(ow, 0);
        p->ent[gObjTimedTextPauseEntryIndex.a].f4 = 0;
        break;
    case 8:
    s8:
        if (Text_GetWindowResumeRequest() != 0) {
            fl = 1;
            p->state = fl;
            Text_SetWindowResumeRequest(0);
            goto l1;
        }
        break;
    case 7:
        if (ow->b4 == 0) break;
        q = (Q *)&p->n;
        if (ow->f19c != 0 && k == 0 && t != 0) {
            if (Touch_GetPos(&xy[1], &xy[0]) != 0) {
                if (t & 1) {
                    r = HitRects_FindAt(ow->f19c, xy[1], xy[0], 1);
                    if (r != -1) q->s6 = r;
                    if (q->sel != q->s6) {
                        ow->f1a4 = (q->sel > q->s6) ? 0xa : 0xb;
                        q->s4 = -1;
                        k = 0;
                        Sound_PlayMenuEffect(8);
                    }
                } else if (t & 2) {
                    r = HitRects_FindAt(ow->f19c, xy[1], xy[0], 1);
                    if (r == -1) k = 2;
                    else if (r == q->s4) k = 1;
                    else {
                        q->s6 = r;
                        k = 0;
                        q->s4 = q->s6;
                    }
                }
            }
            q->sel = q->s6;
        }
        if (k & 1) {
            if (q->fl[q->sel].b0 == 0) {
                HitRects_Unregister(ow->f19c);
                ow->f19c = 0;
                ow->f1a4 = 7;
                if (ow->b9 == 0) {
                    Sound_PlayMenuEffect(1);
                    *(u32 *)((u8 *)ow + 0x270) |= 0x40;
                }
                p->state = 4;
                break;
            }
            ow->f1a4 = 8;
            if (ow->b9 == 0) Sound_PlayMenuEffect(10);
        } else if (k & 2) {
            if (p->b2 == 0) {
                HitRects_Unregister(ow->f19c);
                ow->f19c = 0;
                ow->f1a4 = 9;
                if (ow->b10 == 0) {
                    Sound_PlayMenuEffect(4);
                    if (ow->fc == 1) *(u32 *)((u8 *)ow + 0x270) |= 0x40;
                }
                p->state = 4;
                break;
            }
        }
        if (k & 0x40) {
            r = q->sel;
            if (r == 0) r = q->n;
            q->sel = r - 1;
            q->s6 = ((volatile Q *)q)->sel;
            q->s4 = q->s6;
            Sound_PlayMenuEffect(8);
            ow->f1a4 = 10;
        } else if (k & 0x80) {
            if (q->sel == q->n - 1) q->sel = 0;
            else q->sel = q->sel + 1;
            q->s6 = q->sel;
            q->s4 = q->s6;
            Sound_PlayMenuEffect(8);
            ow->f1a4 = 11;
        } else if (k & 0x20) {
            ow->f1a4 = 12;
        } else if (k & 0x10) {
            ow->f1a4 = 13;
        }
        break;
    }
done:
    return 0;
}
