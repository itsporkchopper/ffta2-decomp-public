#pragma opt_propagation off
#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 f10;
    s16 f12;
    u8 f14;
    u8 f15;
    s32 f18;
    s32 f1c;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} St;

typedef struct { u16 h[4]; } Ent;
typedef struct { Ent e[4]; } Ents;

typedef struct {
    u8 n;
    u8 pad[3];
    s32 A[128];
    s32 B[128];
    u8 rest[0x10c];
} S1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s16 f14;
    s16 f16;
    s16 f18;
    u8 f1a;
    u8 f1b;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x14];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
} S2;

typedef struct {
    s32 h2;
    s32 h1;
    St st;
    Ents ents;
    u16 ids[8];
    u8 buf[16];
    s32 fl[4];
    S1 s1;
    S2 s2;
} W;

typedef struct {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
} F;

extern const Ents gSystemOptionsMenuMessageTableStorage;
extern s32 Msg_MeasureMaxLineWidth(u32, s32);
extern s32 Msg_GetString(u32, s32, s32);
extern s32 Text_CountExpandedUnits(s32);
extern F *func_020a0c74(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Obj_CreateListWindow(void *, void *);
extern void Obj_RequestOpenById(s32 id);
extern void Obj_SetCurrentById(s32);
extern void Msg_CopyRecord(u32, void *);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern s32 Obj_GetStateById(s32);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Obj_RequestCloseById(s32);
extern s32 Obj_GetChoiceIndexById(s32);
extern void Obj_ReplaceListRowTextById(s32, s32, s32, s32);
extern void Obj_ClearWindowTextById(s32);
extern void Obj_SetWindowTextById(s32, void *);
extern void UiTextPanel_HideById(s32);
extern void Obj_DestroyById(s32 *);

#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 System_RunOptionsMenu(u8 *o)
{
    W w;
    s32 mA;
    s32 mB;
    s32 *pB;
    s32 mC;
    u8 i;
    u32 bb;
    u32 cc;
    s32 v;
    u8 *pbuf;
    s32 *pA;
    s32 *pf;
    s32 idx;
    s32 k;
    s32 last;
    s32 st;
    s32 d;
    u16 *pc;

    w.h1 = -1;
    w.h2 = -1;
    mC = mB = mA = 0;
    w.ents = gSystemOptionsMenuMessageTableStorage;
    i = 0;
    goto cond1;
body1:
    v = Msg_MeasureMaxLineWidth(*(u16 *)((u8 *)&w.ents + i * 8), 0);
    if (v > mA) mA = v;
    bb = *(u16 *)((u8 *)&w.ents.e[0].h[1] + i * 8);
    v = Msg_MeasureMaxLineWidth(bb, 0);
    if (v > mB) mB = v;
    cc = *(u16 *)((u8 *)&w.ents.e[0].h[2] + i * 8);
    v = Msg_MeasureMaxLineWidth(cc, 0);
    if (v > mB) mB = v;
    v = Text_CountExpandedUnits(Msg_GetString(bb, 0, 0));
    if (v > mC) mC = v;
    v = Text_CountExpandedUnits(Msg_GetString(cc, 0, 0));
    if (v > mC) mC = v;
    i = i + 1;
cond1:
    if (i < 4) goto body1;
    mA = mA + mB + 0x28;
    w.fl[0] = func_020a0c74()->b0;
    w.fl[1] = func_020a0c74()->b1;
    w.fl[2] = func_020a0c74()->b2;
    w.fl[3] = func_020a0c74()->b4;
    w.ids[0] = 0x90b7;
    w.ids[1] = 0x90b8;
    w.ids[2] = 0x90ba;
    w.ids[3] = 0x90b9;
    w.ids[4] = 0x90bb;
    w.ids[5] = 0x90bc;
    w.ids[6] = 0x90e8;
    w.ids[7] = 0x90e9;
    MI_CpuFill8(&w.s2, 0, 0x4c);
    w.s2.f18 = mA;
    w.s2.f32 = mC;
    w.s2.f24 = 0;
    w.s2.f8 = 3;
    w.s2.f10 = 1;
    w.s2.f1a = 4;
    w.s2.f30 = 0x10;
    w.s2.f4 = 0;
    w.s2.f2c = 1;
    w.s2.f1b = 0;
    w.s2.f20 = 0xd;
    w.s2.b4 = 1;
    w.s2.f14 = (0x100 - (u16)w.s2.f18) / 2;
    w.s2.f16 = 0x18;
    MI_CpuFill8(&w.s1, 0, 0x510);
    w.s1.n = w.s2.f1a;
    i = 0;
    pc = &w.ents.e[0].h[2];
    goto cond2;
body2:
    {
        s32 t0, k0;
        t0 = Msg_GetString(*(u16 *)((u8 *)pc + i * 8), 0, 0);
        pA = w.s1.A;
        mC = (s32)&w.ents.e[0].h[0];
        pf = w.fl;
        mA = (s32)w.s1.B;
        k0 = pf[i];
        pA[i] = t0;
        ((s32 *)mA)[i] = Msg_GetString(*(u16 *)((u8 *)((u16 *)mC + i * 4) + k0 * 2), 0, 0);
    }
    i = i + 1;
cond2:
    if (i < w.s1.n) goto body2;
    w.h1 = Obj_CreateListWindow(&w.s2, &w.s1);
    Obj_RequestOpenById(w.h1);
    Obj_SetCurrentById(w.h1);
    Msg_CopyRecord(w.ids[w.fl[0]], w.buf);
    MI_CpuFill8(&w.st, 0, 0x24);
    w.st.f1c = 1;
    w.st.f8 = 1;
    w.st.f18 = 0;
    w.st.f0 = 0;
    w.st.fc = 0;
    w.st.b3 = 1;
    w.st.b0 = 1;
    w.st.f4 = 2;
    w.st.b1 = 1;
    w.st.f12 = -0x18;
    w.st.f14 = 0xfc;
    w.st.f10 = 2;
    w.st.f15 = 0x28;
    w.h2 = Obj_CreateMessageWindow(&w.st, w.buf);
    Obj_RequestOpenById(w.h2);
    last = 0xfe;
    UiTextPanel_Show(0, 1, 0x23df, 0);
    pf = w.fl;
    for (;;) {
        st = Obj_GetStateById(w.h1);
        k = Touch_GetFlags();
        if (st == 3 && (k & 2) != 0) {
            if (UiTextPanel_GetTouchStateById(1) == 3) {
                Sound_PlayMenuEffect(4);
                st = 9;
            }
        }
        if (st == 9) {
            Obj_RequestCloseById(w.h1);
            Obj_RequestCloseById(w.h2);
            break;
        }
        idx = Obj_GetChoiceIndexById(w.h1);
        if (st == 7 || (d = (s32)((u32)st - 0xc), (u32)d <= 1)) {
            d = (s32)((u32)st - 0xc);
            pf[idx] = pf[idx] ^ 1;
            if ((u32)d <= 1) Sound_PlayMenuEffect(1);
            Obj_ReplaceListRowTextById(w.h1, idx, Msg_GetString(*(u16 *)((u8 *)((&w.ents.e[0].h[0]) + idx * 4) + pf[idx] * 2), 0, 0), 1);
            last = 0xfe;
        }
        if (idx == last && (u32)d > 1) goto skip;
        last = idx;
        Obj_ClearWindowTextById(w.h2);
        Msg_CopyRecord(*(u16 *)((u8 *)&w.ids[idx * 2] + pf[idx] * 2), w.buf);
        Obj_SetWindowTextById(w.h2, w.buf);
skip:
        (*(void (**)(s32))(o + 0xc))(1);
    }
    UiTextPanel_HideById(1);
    func_020a0c74()->b0 = w.fl[0];
    func_020a0c74()->b1 = w.fl[1];
    func_020a0c74()->b2 = w.fl[2];
    func_020a0c74()->b4 = w.fl[3];
    for (;;) {
        if (Obj_GetStateById(w.h1) == 5) {
            Obj_DestroyById(&w.h1);
            break;
        }
        (*(void (**)(s32))(o + 0xc))(1);
    }
    for (;;) {
        if (Obj_GetStateById(w.h2) == 5) {
            Obj_DestroyById(&w.h2);
            break;
        }
        (*(void (**)(s32))(o + 0xc))(1);
    }
    return 0;
}
