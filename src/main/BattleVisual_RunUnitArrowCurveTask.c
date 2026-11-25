#include "types.h"

typedef struct { float x, y, z; } V3;
typedef struct { u8 pad[0xc]; u8 *f0c; u8 pad2[0x18]; u32 f28; } P;
typedef struct { u8 pad[8]; P *f08; void (*f0c)(s32); } S;
typedef struct { u8 pad[0x10]; u32 f10; } X;
typedef struct { u8 pad[0x38]; u32 f38; } Y;
typedef struct { u8 pad[0x60]; float lim; float step; u32 a2; } B;
typedef struct { u8 pad[0xc]; Y *f0c; } PP;

extern X *func_0207b998(void *a);
extern void func_020ed700(u32 a, u32 b, void *c, u32 d);
extern void Battle_ClearArrowCardInstances(void);
extern V3 Curve_EvaluatePointF32(void *buf, u32 a, float t);
extern void func_0206dc48(s32 a, s32 b, s32 c, u32 d, u32 e, u32 f);
extern void func_0206dc98(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern s32 BattleVisual_PresentUnitActionStep(P *p, u32 id, u32 b, u32 c);

void BattleVisual_RunUnitArrowCurveTask(S *s) {
    P *p = s->f08;
    X *x;
    u16 cnt;
    s32 a, b, c;
    float t;
    u32 id, z;
    struct { V3 v; u32 gap; B buf; } w;

    x = func_0207b998(((PP *)p)->f0c);
    func_020ed700(((PP *)p)->f0c->f38, x->f10, &w.buf, 0);
    Battle_ClearArrowCardInstances();
    cnt = 0;
    t = 0;
    goto cond;
body:
    {
        w.v = Curve_EvaluatePointF32(&w.buf, w.buf.a2, t);
        a = 100.0f * w.v.x;
        b = 100.0f * w.v.y;
        c = 100.0f * w.v.z;
        func_0206dc48((s16)a, (s16)b, (s16)c, 0x1f, cnt, 0);
        s->f0c(1);
        cnt = cnt - 0xfff;
        func_0206dc98(7);
        t = t + w.buf.step;
    }
cond:
    if (t < w.buf.lim) goto body;
    id = Unit_GetProperty(x->f10, 2) & 0xff;
    BattleVisual_PresentUnitActionStep(p, id, 0, 0);
    Battle_ClearArrowCardInstances();
    p->f28 &= ~4;
}
