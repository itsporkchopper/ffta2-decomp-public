#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u32 f0, f4, f8; void (*fc)(u32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } Ctx;
typedef struct { u8 pad[0x10]; u8 b10, b11; u16 p12 : 3; u16 v12 : 5; u16 r12 : 8; u8 pad14[0xc]; u32 f20; u8 pad24[8]; u16 h2c; u16 h2e; u8 pad30[4]; u8 b34, b35; u16 h36; u32 f38; } W;
typedef struct {
    u8 pad0[3]; u8 b3; u16 h4; u8 b6, b7, b8, b9, ba, bb; u8 pad_c[10];
    u8 p16_0 : 1; u8 p16_1 : 1; u8 p16_2 : 1; u8 p16_3 : 1; u8 p16_4 : 1; u8 p16_5 : 1; u8 p16_6 : 1; u8 p16_7 : 1;
} R4;
typedef struct { u8 pad[2]; u16 h2; } R68;
typedef struct { u32 f0; u16 h4; u16 h6; u32 f8; u32 fc; } A;
typedef struct { u8 pad[8]; u32 f8; } Tk;
typedef struct {
    u32 f0, f4, f8, fc, f10, f14;
    u8 pad[3];
    u8 p1b_0 : 1; u8 p1b_1 : 1; u8 p1b_2 : 1; u8 p1b_3 : 1; u8 p1b_4 : 1; u8 p1b_5 : 1; u8 p1b_6 : 1; u8 p1b_7 : 1;
} Nd;
typedef struct {
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1;
} F28;
typedef struct {
    u32 f0, f4;
    A *a; W *w; u32 f10; Ctx *ctx; u32 f18; u32 f1c;
    u16 h20; u8 b22; u8 p23; s16 h24; u8 p26[2];
    F28 f28; u8 pad2c[0];
} Q;
typedef struct { Q *q; u8 *buf; s32 tcnt; u32 f_c; } T;
typedef struct {
    u16 b0 : 1; u16 b1 : 1; u16 b2 : 1; u16 b3 : 1; u16 b4 : 1; u16 b5 : 1; u16 b6 : 1; u16 b7 : 1;
    u16 b8 : 1; u16 b9 : 1; u16 b10 : 1; u16 b11 : 1; u16 b12 : 1;
} YF;
typedef struct {
    u32 f0, f4; u32 vt; W *w2; u8 b10; u8 p11; struct { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; } b12; u8 p13[0x101];
    u32 f114; u8 p118[2]; YF f11a; u32 f11c; u8 p120[0xfc]; u32 f21c; Q *f220; u32 f224;
} Y;
typedef struct { u8 b0; u8 p[3]; u8 *buf; s32 ecnt; u32 f0; void *fnA; Q *qa; void *fnB; Q *qb; u8 b10, b11; u8 p2[2]; u32 fl70; u32 mask; u8 pad[4]; } E;

extern u32 func_020cb190(u32 a);
extern void func_020d6c9c(u32 a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 BattleVisual_GetEffectiveAbilityId(W *w);
extern void BattleVisual_CreateActorRenderCopies(Q *q, W *w);
extern void func_02041584(u32 a);
extern void func_020d3a2c(u32 a);
extern void *Task_Create(u32 a, void *f, u32 b, u32 c);
extern void Task_Pause(Vt *v);
extern R4 *func_020cb14c(u32 a);
extern s32 func_02065ee0(u32 a);
extern void func_020250a8(u32 *out, u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern Nd *func_0207b998(W *w);
extern Nd *func_0207b9a0(W *w, Nd *n);
extern void BattleVisual_PresentUnitActionStep(Q *q, u32 b, u32 c, u32 d);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, u32 b);
extern u32 UnitActor_FindByUnit(u8 *a, u32 b);
extern void UnitActor_SetAnimationLayerVisible(u32 a, u32 b, u32 c, u32 d);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
extern s32 func_02048b88(u32 a);
extern s32 func_02048b24(u32 a);
extern s32 func_02048b6c(u32 a);
extern s32 func_02048a3c(u32 a);
extern s32 func_02048c64(u32 a, u32 b);
extern void Sound_PlayBattleEffect(u32 a);
extern void UnitActor_SetAnimationPaused(u32 a, u32 b);
extern u32 func_0207f220(W *w);
extern void EfxPool_CreateInstance(E *e);
extern u32 func_0205913c(u8 *buf, u32 a);
extern s32 Array_ContainsS16(u8 *buf, u32 r6, u32 n);
extern Nd *BattleVisual_FindItemEffectResourceEntry(u32 a, u32 *b);
extern u32 ItemData_GetRecord(u32 a);
extern u32 func_0207c314(u32 a);
extern void func_02024750(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 func_0207d880(W *w);
extern s32 BattleVisual_IsItemEffectSequenceWaitComplete(u32 *a);
extern s32 func_0206ec5c(u32 a);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern s32 func_02065d80(u32 a);
extern void func_020662ac(u8 *s, u32 a, u32 b, u32 c, u32 d);
extern s32 UnitActor_IsAnimationFinished(u32 a);
extern s32 UnitActor_IsAnimationPaused(u32 a);
extern void func_02062d84(u32 a, u32 b, u32 c, u32 d);
extern void Efx_WaitForHandleFinishedOrAbsent(u32 a, Vt *b);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *a);
extern s32 Efx_IsHandleSequenceActive(u32 a, u32 b);
extern void Efx_RequestHandleRelease(u32 a);
extern void UnitActor_QueueAllAnimationWaits(u8 *a);
extern void BattleVisual_ClearActorRenderCopies(Q *q);
extern s32 BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(Q *q);
extern void BattleVisual_ClearTrackedUnitEffects(Q *q);
extern void BattleScript_DispatchActionVisualNative(void);
extern void BattleVisual_RunActionScriptTask(void);
extern void BattleVisual_RunArrowCurveTask(void);
extern void BattleVisual_RunUnitArrowCurveTask(void);
extern void BattleVisual_RunUnitActionStepsTask(void);
extern struct { u8 b0, b1; u8 b2 : 1; } data_02128340;

static inline s32 ltff(A *a) { return (s32)(a->h4 < 0xff); }
#define YIELD(n) (ctx->vt->fc(n))
#define OTHER ((u8 *)ctx + 0x1b8 + 0x9c00)
#define WAITLOOP(x, LB, LC) goto LC; LB: YIELD(1); LC: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, (x)) == 0) goto LB

#define UNPACK(yy) \
    fA = (u8)(yy).f11a.b7; fB = (u8)(yy).f11a.b0; fC = (u8)(yy).f11a.b1; fD = (u8)(yy).f11a.b2; \
    fE = (u8)(yy).f11a.b3; fF = (u8)(yy).f11a.b4; fG = (u8)(yy).f11a.b5; fH = (u8)(yy).f11a.b6; \
    fI = (u8)(yy).f11a.b9; fJ = (u8)(yy).f11a.b10; fK = (u8)(yy).f11a.b11; fL = (u8)(yy).f11a.b8

#define BLOCKX(N) \
    if (w->f38 != 0 && ltff(a)) { \
        if (w->b35 == 1) { \
            UnitActor_SetAnimationLayerVisible(r5, a->h4, 1, 1); \
            UnitActor_SetAnimationLayerVisible(r5, a->h4, 2, 0); \
        } \
        if (w->b35 != 7 && w->b35 != 8) { \
            if (w->v12 == 0 || w->v12 > 4) { \
                WAITLOOP(w->f38, wa##N, wb##N); \
                UnitActor_QueueAnimationByUnit(w->f38, a->h4, w->b34, (u8)(((lq.f28.b1 && lq.h20 != 0) ? 0x40 : 0) | 2), 0); \
                if (w->v12 == 0 && lq.f28.b1 && func_02048b88(lq.h20) != 0 && rec68->h2 != 0xfffb) Sound_PlayBattleEffect(0x4c); \
                WAITLOOP(w->f38, wc##N, wd##N); \
                UnitActor_SetAnimationPaused(r5, 0); \
            } \
        } \
        ly.b12.b6 = 1; \
    }

#define EBLOCK(ee) \
    MI_CpuFill8(&(ee), 0, 0x30); \
    (ee).buf = buf124; \
    (ee).b0 = sp5c; \
    (ee).ecnt = cnt; \
    (ee).f0 = a->f0; \
    (ee).fnA = BattleVisual_PresentUnitActionStep; \
    (ee).qa = &lq; \
    (ee).fnB = BattleVisual_PresentUnitActionStep; \
    (ee).qb = &lq; \
    (ee).b10 = w->b10; \
    (ee).b11 = w->b11; \
    (ee).fl70 = fl70; \
    (ee).mask = func_0207f220(w); \
    EfxPool_CreateInstance(&(ee)); \
    ly.b12.b4 = 1

void BattleVisual_RunActionAnimationEffects(Ctx *ctx, W *w, A *a)
{
    R68 *rec68;
    u32 sp64;
    u8 sp60;
    u8 sp5c;
    s32 cnt;
    u8 fB;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    u8 fG;
    u8 fH;
    u8 fA;
    u8 fL;
    u8 fI;
    u8 fJ;
    u8 fK;
    u8 fM;
    u32 sp20;
    u32 sp1c;
    u8 sp18;
    u32 sp14;
    u32 sp10;
    u32 sp0c;
    u32 sp08;
    Y ly;
    Q lq;
    T lt;
    u8 buf124[0x14];
    u8 buf104[0x20];
    E le1;
    E le2;
    E le3;
    u32 fl70;
    u8 pr[4];
    R4 *r4;
    Nd *n, *r11;
    u32 r5, r6, r10;
    Nd *rr;

    lq.f18 = a->f0;
    rec68 = (R68 *)func_020cb190(w->f20 & 0xffff);
    func_020d6c9c(0x1000);
    MI_CpuFill8(&lq, 0, 0x2c);
    MI_CpuFill8(&ly, 0, 0x228);
    MI_CpuFill8(&lt, 0, 0x10);
    ((u32 *)&ly)[2] = *(u32 *)((u8 *)ctx + 0xc90c);
    ly.f224 = 0;
    ly.f220 = &lq;
    lq.h20 = w->h2e;
    lq.b22 = 0;
    lt.q = &lq;
    lq.a = a;
    lq.w = w;
    lq.ctx = ctx;
    sp64 = BattleVisual_GetEffectiveAbilityId(w);
    if (w->h2c & 0x10) sp64 = w->h36;
    BattleVisual_CreateActorRenderCopies(&lq, w);
    if (w->h2c & 0x20) {
        func_02041584(1);
        func_020d3a2c(1);
    }
    if (a->f8 != 0) {
        Tk *tk;
        ly.f11c = (u32)&a->fc;
        ly.f114 = a->f0;
        ly.b10 = 0;
        ly.f224 = 1;
        ly.w2 = w;
        ly.f21c = (u32)a;
        ly.f0 = (u32)w;
        *(void **)((u8 *)a->f8 + 0x21c) = (void *)BattleScript_DispatchActionVisualNative;
        tk = Task_Create(5, BattleVisual_RunActionScriptTask, 0x1400, 0xa9);
        tk->f8 = (u32)&ly;
        ly.f4 = (u32)tk;
        Task_Pause((Vt *)ly.vt);
        ((Vt *)ly.vt)->fc(1);
    }
    lt.buf = buf124;
    fl70 = 0;
    r4 = func_020cb14c(sp64);
    if (r4->p16_3) fl70 |= 1;
    if (func_02065ee0(w->f38) != 0) func_020250a8(&fl70, 2);
    else func_020250a8(&fl70, w->b34);
    if (r4->p16_6) fl70 |= 8;
    sp5c = sp60 = 0;
    if (w->f38 != 0) {
        sp5c = sp60 = (u8)Unit_GetProperty(w->f38, 2);
    }
    cnt = 0;
    n = func_0207b998(w);
    goto c1;
    b1:
    if (n->f10 != 0) {
        buf124[cnt] = Unit_GetProperty(n->f10, 2);
        if (sp5c == 0) sp5c = buf124[cnt];
        cnt++;
    }
    n = func_0207b9a0(w, n);
    c1:
    if (n != 0) goto b1;
    lt.tcnt = cnt;
    if ((cnt) != 0) BattleVisual_PresentUnitActionStep(&lq, 0, buf124[0], 0);
    lq.f28.b1 = 0;
    if (r4->h4 == 0xffff || r4->h4 == 0xfffd) lq.f28.b1 = 1;
    if (a->f0 != 0) {
        r10 = 0;
        goto c2;
        b2:
        BattleVisual_PresentUnitActionStep(&lq, 0, buf124[r10], 0);
        r10++;
        c2:
        if ((s32)r10 < cnt && (s32)r10 < 5) goto b2;
    }
    sp14 = 0;
    UNPACK(ly);
    fM = sp14;
    sp18 = a->h4 < 0xff;
    sp1c = 0;
    sp20 = 0;
    lq.f28.b7 = 1;
    if (cnt != 0) {
        BattleVisual_PresentUnitActionStep(&lq, sp1c, buf124[0], sp1c);
        r11 = func_0207b998(w);
        if (r11 != 0 && r11->f14 != 0) {
            WAITLOOP(r11->f10, wl1, wl2);
        }
    }
    if (w->f38 == 0) r5 = 0;
    else r5 = UnitActor_FindByUnit(OTHER, w->f38);
    switch (a->h4 < 0xff) {
    default:
        if (r4->b6 == 0xfe && r4->b7 != 0) break;
        BLOCKX(1)
        break;
    case 0:
        break;
    }
    if (r4->b3 != 0xff && ltff(a)) {
        if (fC == 0 && r4->b6 == 0xfe && r4->b7 != 0) {
            fC = 1;
            YIELD(r4->b7);
            BLOCKX(2)
        }
    } else {
        fB = 1;
        if (a->f0 != 0) {
            EBLOCK(le1);
        }
        if (fC == 0 && r4->b6 == 0xfe && r4->b7 != 0) {
            fC = 1;
            YIELD(r4->b7);
            BLOCKX(3)
        }
        if (fC == 0 && r4->b6 == 0xff && r4->b7 != 0) {
            fC = 1;
            if (r5) UnitActor_SetAnimationPaused(r5, fC);
            YIELD(r4->b7);
            if (r5) UnitActor_SetAnimationPaused(r5, 0);
        }
    }
    if (w->f38 == 0) goto done;
    r5 = UnitActor_FindByUnit(OTHER, w->f38);
    r11 = func_0207b998(w);
    top:
    r10 = 0;
    sp10 = 0;
    if (ly.f11a.b12) {
        UNPACK(ly);
        ly.f11a.b12 = 0;
    }
    if (lq.f28.b4) {
        fB = fA = 1;
        fC = fA; fD = fA; fE = fA; fF = fA; fG = fA; fH = fA; fI = fA; fJ = fA; fK = fA; fL = fA; fM = fA;
    }
    YIELD(1);
    if (r5 == 0) r6 = 0;
    else r6 = func_0205913c(buf104, r5);
    if (fA == 0 && Array_ContainsS16(buf104, r6, 0) != 0) { r10 = 1; fA = 1; }
    if (fL == 0 && Array_ContainsS16(buf104, r6, 2) != 0) { r10 = 1; fL = 1; }
    if (r10 != 0) {
        sp0c = 0;
        rr = BattleVisual_FindItemEffectResourceEntry(lq.h20, &a->fc);
        if (lq.f28.b1) {
            if (func_02048b24(lq.h20) != 0) {
                Sound_PlayBattleEffect(0x4b);
                sp0c = 1;
            } else if (func_02048b88(lq.h20) != 0) {
                if (w->v12 == 0) Sound_PlayBattleEffect(*(u8 *)(ItemData_GetRecord(lq.h20) + 0xd));
                sp0c = 1;
            }
        }
        if (rr != 0 && sp0c == 0) {
            if (lq.f28.b1 && func_02048b6c(lq.h20) != 0) {
                if (rec68->h2 != 0xfffb) Sound_PlayBattleEffect(0x4c);
            } else if (rr != 0) {
                if (func_02048a3c(lq.h20) == 0 && !r4->p16_5) {
                    sp08 = 0;
                    if (w->b35 == 1 || r4->h4 == 0xfffd) {
                        if (*(u16 *)ItemData_GetRecord(lq.h20) != 6 && fL == 0) sp08 = 1;
                    }
                    func_02024750(rr->f0, func_0207c314((u8)a->h6), sp60, 0, 0, sp08);
                }
                if (func_02048c64(lq.h20, sp64) != 0 && rr != 0 && w->v12 == 0) Sound_PlayBattleEffect(*(u16 *)((u8 *)rr + 8));
            }
        }
        if (r11 == 0 || !r11->p1b_4) func_02048c64(lq.h20, sp64);
        fA = 1;
    }
    if (fB == 0 && Array_ContainsS16(buf104, r6, r4->b3) != 0) {
        fB = 1;
        if (a->f0 != 0) {
            EBLOCK(le2);
        }
        if (fC == 0 && r4->b6 == 0xfe && r4->b7 != 0) {
            fC = 1;
            YIELD(r4->b7);
            BLOCKX(4)
        }
        if (fC == 0 && r4->b6 == 0xff && r4->b7 != 0) {
            if (r5) UnitActor_SetAnimationPaused(r5, 1);
            YIELD(r4->b7);
            if (r5) UnitActor_SetAnimationPaused(r5, 0);
        }
    }
    if (fM == 0 && Array_ContainsS16(buf104, r6, 0xf) != 0) {
        Sound_PlayBattleEffect(0x17);
        fM = 1;
    }
    if (sp20 == 0 && Array_ContainsS16(buf104, r6, 0x16) != 0) {
        sp20 = 1;
        Sound_PlayBattleEffect(0x5a);
    }
    if (Array_ContainsS16(buf104, r6, 0x15) != 0) {
        switch (sp1c) {
        case 0: Sound_PlayBattleEffect(0x30); break;
        case 1: Sound_PlayBattleEffect(0x31); break;
        case 2: Sound_PlayBattleEffect(0x32); break;
        }
        sp1c = (u8)(sp1c + 1);
    }
    if (fC == 0 && Array_ContainsS16(buf104, r6, r4->b6) != 0) {
        fC = 1;
        if (r4->b7 != 0) {
            if (r5) UnitActor_SetAnimationPaused(r5, fC);
            YIELD(r4->b7);
            if (r5) UnitActor_SetAnimationPaused(r5, 0);
        }
    }
    if (fD == 0 && Array_ContainsS16(buf104, r6, r4->b8) != 0) {
        fD = 1;
        if (r4->b9 != 0) {
            if (r5) UnitActor_SetAnimationPaused(r5, fD);
            YIELD(r4->b9);
            if (r5) UnitActor_SetAnimationPaused(r5, 0);
        }
    }
    if (fE == 0 && Array_ContainsS16(buf104, r6, r4->ba) != 0) {
        fE = 1;
        if (r4->bb != 0) {
            if (r5) UnitActor_SetAnimationPaused(r5, fE);
            YIELD(r4->bb);
            if (r5) UnitActor_SetAnimationPaused(r5, 0);
        }
    }
    if (fK == 0 && Array_ContainsS16(buf104, r6, 0x10) != 0) {
        fK = 1;
        Sound_PlayBattleEffect(0x57);
    }
    if (fI == 0 && Array_ContainsS16(buf104, r6, 0xe) != 0) {
        fI = 1;
        if (func_0206ec5c(w->f38) != 0) {
            Unit_GetTilePosition(w->f38, &pr[3], &pr[2]);
            func_020662ac((u8 *)ctx + 0x3e0 + 0xc000, pr[3], pr[2], func_02065d80(w->f38) != 0, 1);
        }
    }
    if (fJ == 0 && Array_ContainsS16(buf104, r6, 0xd) != 0) {
        fJ = 1;
        if (func_0206ec5c(w->f38) != 0) {
            Unit_GetTilePosition(w->f38, &pr[1], &pr[0]);
            func_020662ac((u8 *)ctx + 0x3e0 + 0xc000, pr[1], pr[0], func_02065d80(w->f38) != 0, 0);
        }
    }
    if (fF == 0 && Array_ContainsS16(buf104, r6, 9) != 0) {
        lq.b22 = 0;
        sp10 = 1;
        fF = 1;
    }
    if (fG == 0 && Array_ContainsS16(buf104, r6, 3) != 0) {
        if (func_0207d880(w) != 0) lq.b22 = 1;
        sp10 = 1;
        fG = 1;
    }
    if (sp10 != 0) {
        if (lq.f28.b1) {
            if (func_02048b24(lq.h20) != 0 || func_02048b6c(lq.h20) != 0) Sound_PlayBattleEffect(*(u8 *)(ItemData_GetRecord(lq.h20) + 0xd));
        }
        if (r11 != 0 && r11->p1b_4) {
            Tk *tk;
            lq.f28.b2 = 1;
            lq.f10 = (u32)r11 + 0x1c;
            lq.f28.b0 = 1;
            tk = Task_Create(5, BattleVisual_RunArrowCurveTask, 0x1000, 0xa9);
            sp14 = (u32)tk;
            tk->f8 = (u32)&lq;
        } else if (func_02048c64(lq.h20, sp64) != 0) {
            Tk *tk;
            lq.f28.b2 = 1;
            lq.f10 = (u32)r11 + 0x1c;
            tk = Task_Create(5, BattleVisual_RunUnitArrowCurveTask, 0x1000, 0xa9);
            sp14 = (u32)tk;
            tk->f8 = (u32)&lq;
        } else if (a->f0 == 0) {
            Tk *tk = Task_Create(5, BattleVisual_RunUnitActionStepsTask, 0x1000, 0xa9);
            lt.f_c = (u32)tk;
            tk->f8 = (u32)&lt;
        }
    }
    if (fH == 0 && Array_ContainsS16(buf104, r6, 1) != 0) {
        fH = 1;
        if (r5 != 0) {
            UnitActor_SetAnimationPaused(r5, fH);
            w1: if (BattleVisual_IsItemEffectSequenceWaitComplete(&a->fc) == 0 || lq.f28.b2) { YIELD(1); goto w1; }
            UnitActor_SetAnimationPaused(r5, 0);
            if (w->b35 == 1) {
                func_02062d84(r5, a->h4, lq.h20, *(u16 *)((u8 *)r11 + 0x9e));
                lq.h20 = *(u16 *)((u8 *)r11 + 0x9e);
            }
            if (func_0207d880(w) != 0) lq.b22 = 1;
        }
    }
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, w->f38) == 0) goto top;
    if (UnitActor_IsAnimationFinished(r5) == 0 && UnitActor_IsAnimationPaused(r5) == 0) goto top;
    if (lq.f28.b5) {
        if (UnitActor_IsAnimationFinished(r5) == 0) goto top;
        lq.f28.b6 = 1;
        goto top;
    }
    if (sp18 != 0 && (sp18 == 0 || !ly.b12.b6)) goto top;
    if (fB == 0) {
        EBLOCK(le3);
    }
done:
    Efx_WaitForHandleFinishedOrAbsent(a->f0, ctx->vt);
    { u8 *o = (u8 *)ctx; goto other_test;
    other_body: YIELD(1);
    other_test: if (UnitActor_AreAllQueuesEmpty(o + 0x1b8 + 0x9c00) == 0) goto other_body; }
    ly.b12.b5 = 1;
    if (sp14 != 0) {
        goto bit_test;
        bit_body: YIELD(1);
        bit_test: if (lq.f28.b2) goto bit_body;
    }
    func_020d6c9c(0x1000);
    if (lq.f1c != 0) {
        goto object_test;
        object_body: YIELD(1);
        object_test: if (Efx_IsHandleSequenceActive(lq.f1c, 4) != 0) goto object_body;
        Efx_RequestHandleRelease(lq.f1c);
        lq.f1c = 0;
    }
    do { YIELD(1); } while (ly.f224 != 0);
    w2: if (lt.f_c != 0) { YIELD(1); goto w2; }
    do { YIELD(1); } while (BattleVisual_IsItemEffectSequenceWaitComplete(&a->fc) == 0);
    func_020d3a2c(0);
    func_02041584(0);
    do { YIELD(1); } while (data_02128340.b2);
    UnitActor_QueueAllAnimationWaits(OTHER);
    {
        s32 v;
        goto investigator_cleanup_cond;
    investigator_cleanup_body:
        YIELD(1);
    investigator_cleanup_cond:
        if (Battle_GetContext() == 0) v = 1;
        else v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
        if (v == 0) goto investigator_cleanup_body;
    }
    BattleVisual_ClearActorRenderCopies(&lq);
    goto q_test;
    q_body: YIELD(1);
    q_test: if (BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(&lq) == 0) goto q_body;
    BattleVisual_ClearTrackedUnitEffects(&lq);
}
