#include "types.h"
#pragma opt_common_subs off

typedef struct {
    u8 pad0;
    u8 f1;
    u8 f2[6];
    u8 f8;
    u8 f9;
    u8 pad[0xb];
    u8 f15;
    u8 pad16[2];
    s16 f18;
    s16 f1a[6];
    s16 f26;
    u8 pad28[4];
    void *commandResources[16];
} S;
typedef struct {
    void *commands[0x18];
    S *descriptor;
    s32 previousPositionWhole;
    s32 positionFx12;
    s8 b0 : 1;
    s8 b1 : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    s8 f6d;
    s8 serialCounter;
    u8 pad6f;
    s32 f70;
    s32 f74;
} O;
typedef struct {
    u8 pad0[0x14];
    u8 b0 : 1;
    u8 pad1[0x13];
} Sub;
typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[0x10];
    Sub *t[1];
} Tbl;
typedef struct {
    Tbl *descriptor;
    s16 serial;
    u8 pad6[6];
    s8 contextIndex;
} E;
typedef struct {
    u8 pad0[0x10];
    u8 f10[0x1df];
    u8 f1ef;
    u8 pad1f0[2];
    u16 pad1f2_0 : 10;
    u16 f1f2_10 : 1;
    u16 pad1f2_11 : 5;
    u8 pad1f4[8];
    s32 f1fc;
    u8 pad200[4];
    void (*f204)(u32, u32, u32, u32);
    u32 f208;
    u8 pad20c[0x18];
    u32 f224;
} G;
extern O *gEfxCurrentSequenceContext;
extern G *gEfxCurrentInstance;
extern struct { u32 f0; u32 f4; } *gEfxCurrentNodeContext;
extern s32 EfxCommand_AdvancePlayback(void *, s32, s32);
extern s32 EfxNode_RequestTransformKeyRelease(s32, s32);
extern void EfxTransform_ReleaseByKeyAndContext(s32, s32);
extern void func_0203a24c(void *);
extern void Mem_FreeAny(void *);
extern void EfxSequence_StartUntaggedCommand(O *, void *, s32);
extern s32 Efx_GetInitialOrExternalInputValue(s32);

#pragma opt_propagation off
#pragma opt_lifetimes off
s32 EfxSequence_Update(O *sequence, s32 delta)
{
    s32 k;
    s32 entryCount;
    s32 contextIndex;
    s32 i;
    E *command;
    s32 serial;
    s32 ret = 0;
    s32 positionWhole;
    gEfxCurrentSequenceContext = sequence;
    sequence->positionFx12 = (sequence->positionFx12 + delta) & 0x7fffffff;
    positionWhole = sequence->positionFx12 >> 12;
    i = 0;
    goto c0;
b0:
    {
        command = sequence->commands[i];
        if (command != 0) {
            serial = command->serial;
            contextIndex = command->contextIndex;
            if (EfxCommand_AdvancePlayback(command, delta, i) == 0) {
                if (EfxNode_RequestTransformKeyRelease(serial, (s8)contextIndex) == 0) {
                    entryCount = command->descriptor->f3;
                    k = 1;
                    goto ck;
bk:
                    {
                        Sub *sb = command->descriptor->t[k];
                        if (sb != 0 && ((u8 *)sb)[1] == 1) {
                            if (sb->b0 == 1) {
                                EfxTransform_ReleaseByKeyAndContext(command->serial | (((u8 *)sb)[0] << 8), command->contextIndex);
                            } else {
                                EfxTransform_ReleaseByKeyAndContext(serial, contextIndex);
                            }
                        }
                    }
                    k++;
ck:
                    if (k < entryCount) goto bk;
                }
                if (((void **)gEfxCurrentSequenceContext)[i] != 0) {
                    func_0203a24c(command);
                    Mem_FreeAny(command);
                    sequence->commands[i] = 0;
                }
            } else {
                ret |= 1;
            }
        }
    }
    i++;
c0:
    if (i < 0x18) goto b0;
    if (gEfxCurrentInstance->f1f2_10) goto finish;
    {
        S *descriptor = sequence->descriptor;
        if (descriptor->f1 != 0 && descriptor->f18 > sequence->previousPositionWhole) {
            if (descriptor->f18 > positionWhole) {
                ret |= 2;
            } else {
                EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[descriptor->f1], -1);
                ret |= 1;
            }
        }
    }
    i = 0;
    goto c1;
b1:
    {
        S *descriptor = sequence->descriptor;
        u8 *q2 = (u8 *)descriptor + 2;
        u32 k = q2[i];
        if (k != 0 && descriptor->f1a[i] > sequence->previousPositionWhole) {
            if (descriptor->f1a[i] <= positionWhole) {
                EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[k], -1);
                if (i == 0) gEfxCurrentInstance->f1fc = sequence->serialCounter - 1;
                ret |= 1;
            } else {
                ret |= 2;
            }
        }
    }
    i++;
c1:
    if (i < 6) goto b1;
    if (sequence->b1) {
        i = 0;
        goto c2;
b2:
        if (sequence->commands[i] != 0) goto finish;
        i++;
c2:
        if (i < 0x18) goto b2;
        return 0;
    }
    if (ret != 0 || sequence->b0) {
        if (ret > 1 || sequence->descriptor->f15 == 0 || sequence->f6d != gEfxCurrentInstance->f1ef) goto b4c;
    }
L2:
    i = 0;
    goto c3;
b3:
    if (sequence->commands[i] != 0) goto finish;
    i++;
c3:
    if (i < 0x18) goto b3;
    if (gEfxCurrentNodeContext->f4 != 0) goto finish;
    {
        S *descriptor = sequence->descriptor;
        if (descriptor->f8 != 0) {
            EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[descriptor->f8], -1);
            sequence->b1 = 1;
            goto finish;
        }
        return 0;
    }
b4c:
    if (sequence->f6d != 0) {
        sequence->f74 += delta >> 12;
        if (sequence->f74 < sequence->f70) goto finish;
        sequence->f74 -= sequence->f70;
    } else {
        if (!sequence->b0) goto finish;
        {
            S *descriptor = sequence->descriptor;
            if (descriptor->f26 <= sequence->previousPositionWhole) goto finish;
            if (descriptor->f26 > positionWhole) goto finish;
        }
    }
    if (sequence->descriptor->f9 == 0) goto finish;
    for (;;) {
        if (Efx_GetInitialOrExternalInputValue(sequence->f6d) != -1) {
            s32 idx = sequence->f6d;
            s32 nxt = idx + 1;
            G *g = gEfxCurrentInstance;
            u32 mask;
            s32 sh;
            u32 fb;
            sh = (u8)nxt - 1;
            mask = g->f224;
            /* mwcc emits ARM register shifts: counts32..255 (including low-byte255) test zero. */
            if (((mask & (1 << sh)) >> sh) != 0) {
                s32 cnt;
                void (*fn)(u32, u32, u32, u32) = g->f204;
                if (fn != 0) {
                    cnt = g->f1ef;
                    fb = g->f10[idx];
                    if (cnt == 1 || idx == cnt - 1) {
                        fn((*(G *volatile *)&gEfxCurrentInstance)->f208, fb, 0, cnt - 1);
                    } else {
                        fn(g->f208, fb, g->f10[nxt], idx);
                    }
                }
                sequence->f74 = sequence->f74 + (sequence->f70 - 0x28);
            } else {
                EfxSequence_StartUntaggedCommand(sequence, sequence->descriptor->commandResources[sequence->descriptor->f9], idx);
            }
            sequence->f6d++;
            goto finish;
        }
        sequence->f6d++;
        if (sequence->f6d == gEfxCurrentInstance->f1ef) goto L2;
    }
finish:
    sequence->previousPositionWhole = positionWhole;
    return 1;
}
