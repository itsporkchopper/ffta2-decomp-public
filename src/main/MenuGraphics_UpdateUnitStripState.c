#include "types.h"
typedef struct { u32 key; s16 f4; s16 f6; s16 f8; s16 fa; s16 fc; u8 pad[2]; u8 f10[0x1c]; u8 b2c; u8 f2d : 1; u8 pad2[2]; } E;
typedef struct {
    E e[9];
    s32 f1b0; u32 pad0; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; u8 b1c8; u8 b1c9;
    u8 p1[0x6bc - 0x1ca];
    s32 f6bc; u8 b6c0; u8 b6c1; u8 p2[0x6d5 - 0x6c2]; u8 b6d5;
    u8 p3[0x76d - 0x6d6]; u8 b76d;
    u8 p4[0x860 - 0x76e]; s32 f860;
    u32 fb0 : 1; u32 fb1 : 1; u32 fb2 : 1; u32 fb3 : 1; u32 fb4 : 1; u32 fb5 : 1; u32 fb6 : 1; u32 fb7 : 1;
    u32 fb8 : 1; u32 fb9 : 1; u32 fb10 : 1; u32 fb11 : 1;
} M;
typedef struct { u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; } FL;
typedef struct { u8 b0; u8 b1; u8 p[2]; u32 ids[12]; u32 n34[9]; FL fl[16]; } X;
typedef struct { u8 pad[0x2e0]; u32 f2e0; u32 h; u32 f2e8; u32 g; u8 b2f0; u8 b2f1; u8 b2f2; u8 b2f3; } A;
typedef struct { u32 h; u32 g; } Q;
typedef struct { u8 pad[0x90]; A a[0x18]; u8 p1[0x2dc + 0x5400 - 0x90 - 0x18 * 0x2f4]; Q q[0x18]; } P;
extern P *data_0213050c;
extern M (data_02130510);
extern u32 (gMenuGraphicsUnitListTransitionPayload[]);
extern u8 (data_0213073c[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftMode[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftUnits[]);
extern u8 (gMenuGraphicsFirstQueuedUnitStripShiftStepCount[]);
extern u8 (data_02130769[]);
extern s16 (gMenuGraphicsUnitStripFirstSlotX[]);
extern struct { u8 pad[0x10]; s32 f10; s32 f14; u8 pad2[0x58 - 0x18]; } data_02130174;
extern s32 MenuGraphics_PollCachedUnitResourceLoads(void);
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern void Mem_FreeThunk(u32);
extern void Sound_PlayMenuEffect(s32);
extern void MenuGraphics_ShiftUnitStripEntries(u32, void *, s32);
extern void MenuGraphics_UpdateUnitAnimationAndPalettes(void);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern void MenuGraphics_RefreshUnitStripFlagBits(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void MenuGraphics_ResetStatusTextCache(s32);
extern u32 MenuGraphics_FindUnitResourceSlot(u32);
extern u32 MenuGraphics_FindUnitResourceBufferIndex(u32);
extern void MenuGraphics_ResetUnitResourceSlot(u32);
extern s32 Array_ContainsPointer(u32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(u32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern u32 Unit_GetProperty(u32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_ReleaseStateWhenReadsComplete(void);
extern void MenuGraphics_InitializeState(void);
extern void MenuGraphics_AppendUnitPreview(u32, s32);
extern s32 Task_Create(s32, void *, s32, s32);
extern void MenuGraphics_RunMirroredUnitPreviewSequence(void);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void MenuGraphics_UpdateUnitStripState(void)
{
    //DECL
    s32 res;
    s32 res4;
    u32 h;
    A *a;
    u8 found;
    u32 k;
    X *x;
    Q *q;
    u8 kk;
    s32 j;
    s32 v;
    s32 i0;
    s32 i3;
    s32 i5;
    s32 first;
    u32 k1;
    X *x5;
    u8 found5;
    E *e;
//ENDDECL
    if (MenuGraphics_PollCachedUnitResourceLoads() == 0) return;
    i0 = 0;
    goto cq;
bq:
    q = &data_0213050c->q[i0];
    if (q->h != 0) {
        if (FileEntry_IsDone(q->h) != 0) {
            FileEntry_Close(q->h);
            q->h = 0;
            if (q->g != 0) {
                Mem_FreeThunk(q->g);
                q->g = 0;
            }
        }
    }
    i0++;
cq:
    if (i0 < 0x18) goto bq;
    switch (data_02130510.f1b0) {
    case 0:
        return;
    case 1:
    L1:
        if (data_02130510.b1c8 != 0) {
            data_02130510.f1b0 = 3;
            k1 = data_02130510.e[4].key;
            i3 = 0;
            goto c1;
b1:
            if (k1 != gMenuGraphicsUnitListTransitionPayload[i3]) {
                data_02130510.f6bc = 0;
                goto L3;
            }
            i3++;
c1:
            if (i3 < data_02130510.b1c9) goto b1;
            k1 = 0;
            goto L3;
        }
        i0 = 0;
        goto c1b;
b1b:
        if (data_0213073c[i0 * 0x30] != 0) {
            s32 s1;
            u8 s0 = gMenuGraphicsFirstQueuedUnitStripShiftStepCount[i0 * 0x30];
            s32 n;
            u32 shifted_count;
            s1 = data_02130769[i0 * 0x30];
            if (s1 < s0 / 2) n = s1 + 1; else n = s0 - s1;
            if (s1 == s0 - 1) {
                data_02130510.f6bc = 1;
                shifted_count = (u32)n << 12;
            } else {
                data_02130510.f6bc = 0;
                shifted_count = (u32)n << 12;
            }
            MenuGraphics_ShiftUnitStripEntries(*(u32 *)(gMenuGraphicsFirstQueuedUnitStripShiftMode + (u32)i0 * 0x30), gMenuGraphicsFirstQueuedUnitStripShiftUnits + (u32)i0 * 0x30, (s32)shifted_count);
            data_0213073c[i0 * 0x30] = 0;
            goto L2;
        }
        i0++;
c1b:
        if (i0 < 0x18) goto b1b;
        if (data_02130510.b6d5 != 0) {
            data_02130510.b6d5--;
        } else if (data_02130510.fb7 == 0) {
            data_02130510.fb1 = 1;
            data_02130510.fb2 = 1;
            data_02130510.fb0 = 1;
            data_02130510.fb3 = 1;
        }
        data_02130510.f1b8 = 0x2000;
        MenuGraphics_UpdateUnitAnimationAndPalettes();
        data_02130510.fb11 = 0;
        return;
    case 2:
    L2:
        res = 1;
        i0 = 0;
        goto c2;
b2:
        e = &data_02130510.e[i0];
        v = e->fc;
        if (v == 0) {
            if (i0 == 4 && data_02130510.f6bc != 0) {
                res = 0;
                data_02130510.f1b8 += (u32)data_02130510.f1bc;
                if (data_02130510.f1b8 >= 0x2000 && data_02130510.f1bc >= 0) {
                    if (data_02130510.f1bc != 0) Sound_PlayMenuEffect(8);
                    data_02130510.f1b8 = 0x2000;
                    res = 1;
                    data_02130510.f1bc = 0;
                }
            }
        } else {
            res = 0;
            if ((s32)((u32)(e->f4 + v - e->fa) * (u32)(e->f4 - e->fa)) <= 0) {
                e->f4 = e->fa;
                e->fc = 0;
            } else {
                e->f4 += v;
            }
        }
        i0++;
c2:
        if (i0 < 9) goto b2;
        if (res != 0) {
            data_02130510.f6bc = 1;
            data_02130510.f1b0 = 1;
            MenuGraphics_EnableUnitAnimationAdvance();
            MenuGraphics_RefreshUnitStripFlagBits();
            goto L1;
        }
        data_02130510.fb11 = 1;
        return;
    case 3:
    L3:
        x = (X *)&data_02130510.b1c8;
        found = 1;
        j = 0;
        goto c3;
b3:
        h = x->ids[j];
        i3 = 0;
        goto c3b;
b3b:
        e = &data_02130510.e[i3];
        if (e->key == h) {
            e->f6 += e->f8;
            e->f8 += 1;
            if (e->f6 < 0xe8) found = 0;
        }
        i3++;
c3b:
        if (i3 < 9) goto b3b;
        if (h == data_02130510.e[4].key) {
            data_02130510.fb1 = 0;
            MenuGraphics_ClearStatusTextObject();
            MenuGraphics_ResetStatusTextCache(0);
            data_02130510.fb2 = 0;
        }
        j++;
c3:
        if (j < x->b1) goto b3;
        if (found == 0) return;
        if (data_02130510.b76d == 1) {
            data_02130510.f1b0 = 5;
            goto L5;
        }
    L3b:
        i3 = 0;
        goto c3c;
b3c:
        e = &data_02130510.e[i3];
        e->f6 = 0xb8;
        e->f8 = 0;
        i3++;
c3c:
        if (i3 < 9) goto b3c;
        x = (X *)&data_02130510.b1c8;
        i3 = 0;
        goto c3d;
b3d:
        h = x->ids[i3];
        k = MenuGraphics_FindUnitResourceSlot(h);
        a = &data_0213050c->a[MenuGraphics_FindUnitResourceBufferIndex(h)];
        if (x->fl[i3].f0 == 1 || x->fl[i3].f1 == 1) {
            if (x->fl[i3].f2 == 0) a->f2e0 = 0;
        }
        a->b2f2 |= 4;
        if (k != 0) MenuGraphics_ResetUnitResourceSlot(k);
        i3++;
c3d:
        if (i3 < x->b1) goto b3d;
        i3 = 0;
        goto c3e;
b3e:
        if (Array_ContainsPointer(data_02130510.e[i3].key, x->n34, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(data_02130510.e[i3].key);
        }
        i3++;
c3e:
        if (i3 < 9) goto b3e;
        MenuGraphics_EnsureUnitStripTransfers(x->n34);
        kk = 0;
        i3 = 0;
        goto c3f;
b3f:
        e = &data_02130510.e[i3];
        if (i3 < 4) {
            e->key = 0;
        } else {
            j = 0;
            goto c3g;
b3g:
            k = x->ids[j];
            h = kk + i3;
            if ((s32)h < 9) {
                { u32 w = data_02130510.e[h].key; if (w == k) kk = kk + 1; }
            }
            j++;
c3g:
            if (j < x->b1) goto b3g;
            e->key = x->n34[i3];
            e->f2d = (Unit_GetProperty(e->key, 8) & 1) != 0;
            e->f4 = gMenuGraphicsUnitStripFirstSlotX[i3 + kk];
            e->fa = gMenuGraphicsUnitStripFirstSlotX[i3];
            if (i3 == 4) {
                e->fc = FX_DivS32((e->fa - e->f4) * 2, 10);
            } else {
                e->fc = FX_DivS32(e->fa - e->f4, 10);
            }
            e->b2c = 0;
            MenuGraphics_RebuildUnitStatusIconSelection(e->f10, e->key);
        }
        i3++;
c3f:
        if (i3 < 9) goto b3f;
        data_02130510.f1b0 = 2;
        x->b0 = 0;
        if (data_02130510.f6bc != 0) {
            data_02130510.f1b8 = 0x1000;
            data_02130510.f1bc = 0x500;
            data_02130510.f1c0 = 0x2000;
            data_02130510.f1c4 = 0x200;
        }
        MenuGraphics_RefreshUnitStripFlagBits();
        return;
    case 4:
        res4 = 1;
        i5 = 0;
        goto c4;
b4:
        e = &data_02130510.e[i5];
        if (e->fc != 0) {
            res4 = 0;
            if ((s32)((u32)(e->f4 + e->fc - e->fa) * (u32)(e->f4 - e->fa)) <= 0) {
                e->f4 = e->fa;
                e->fc = 0;
            } else {
                e->f4 += e->fc;
            }
        }
        i5++;
c4:
        if (i5 < 9) goto b4;
        if (res4 != 0) {
            data_02130510.f6bc = 1;
            data_02130510.f1b0 = 0;
            data_02130174.f14 = 6;
            MI_CpuFill8(&data_02130510, 0, 0x1b0);
            MenuGraphics_ReleaseStateWhenReadsComplete();
            MenuGraphics_InitializeState();
        }
        MenuGraphics_ClearStatusTextObject();
        return;
    case 5:
    L5:
        if (data_02130510.f860 == 0) {
            x5 = (X *)&data_02130510.b1c8;
            found5 = 0;
            first = 1;
            j = 0;
            goto c5;
b5:
            h = x5->ids[j];
            if (x5->fl[j].f0 == 0 && x5->fl[j].f1 == 0 && x5->fl[j].f2 == 0 && x5->fl[j].f4 == 1 && x5->fl[j].f3 == 1) {
                MenuGraphics_AppendUnitPreview(h, first);
                found5 = 1;
                first = 0;
            }
            j++;
c5:
            if (j < x5->b1) goto b5;
            if (found5 == 0) goto L3b;
            data_02130510.f860 = Task_Create(3, MenuGraphics_RunMirroredUnitPreviewSequence, 0x2000, 0xaf);
            data_02130174.f10 = 0;
        }
        if (data_02130174.f10 == 0) return;
        *(volatile s32 *)&data_02130510.f860 = 0;
        goto L3b;
    }
}
