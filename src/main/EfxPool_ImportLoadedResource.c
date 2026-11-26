#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    u8 b[0x100];
} Buf;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u16 h4;
    u8 pad2[0x24c - 6];
} Req;

typedef struct Ent {
    u8 b0;
    u8 pad1[0x11];
    u8 name[0x18];
    u8 b2a;
    u8 pad2b;
    u32 w2c;
    u8 pad30[4];
} Ent;

typedef struct Grp {
    u8 b0;
    u8 b1;
    u8 pad2[0xe];
    u8 cnt;
    u8 pad11[3];
    Ent e[1];
} Grp;

typedef struct Lst {
    u8 pad[3];
    u8 cnt;
    u8 pad4[0x10];
    Grp *g[1];
} Lst;

typedef struct Top {
    u8 pad[4];
    u8 pad4[0x28];
    Lst *l[1];
} Top;

typedef struct N {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u16 h14;
    u8 b16 : 4;
    u8 b16h : 4;
    u8 b17;
    u32 w18;
    u32 w1c;
    u8 b20;
    u8 pad21[3];
    u32 w24;
} N;

typedef struct { u32 f0; u32 *e[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;
extern u8 data_02119800[];
extern u8 gEfxAudioCommonArchiveSkipTag[];
extern u8 gEfxAudioEventArchiveSkipTag[];
extern u8 gEfxAudioSumnArchiveSkipTag[];
extern void MI_CpuFill8(void *, u32, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern s32 Efx_ParseResource(u32, u32);
extern u32 Efx_CreateResourceGroup(void *);
extern u32 Efx_GetLoadBuffer(u32);
extern void Efx_ResetLoadRequest(u32);
extern s32 strstr(u8 *, u8 *);
extern void strcat(u8 *, u8 *);
extern void EfxAudio_RetainArchive(u32 *, u8 *, u32);

void EfxPool_ImportLoadedResource(N *n)
{
    u32 i;
    u32 j;
    u32 *u;
    u32 *t;
    u32 k;
    Req q;
    Buf buf;
    u8 *r9;
    u8 *e;

    if (n->w24 == 5) {
        Mem_SetAllocMode(5);
    }
    MI_CpuFill8(&q, 0, 0x24c);
    q.b0 = 1;
    q.h4 = n->h14;
    n->w4 = Efx_CreateResourceGroup(&q);
    if (Efx_ParseResource(Efx_GetLoadBuffer(n->wc), n->w10) == 0) {
        Efx_ResetLoadRequest(n->wc);
        if (n->w24 == 5) {
            Mem_ResetAllocMode();
        }
        n->b16 = 4;
        return;
    }
    Efx_ResetLoadRequest(n->wc);
    i = 0;
    n->b16 = 8;
    u = gEfxCurrentSequenceResourceTable->e[n->b20];
    goto ci;
bi:
    t = (u32 *)u[i + 0xb];
    if (t != 0) {
        j = 0;
        goto cj;
bj:
        r9 = (u8 *)t[j + 5];
        if (r9 != 0 && r9[1] == 2) {
            k = 0;
            goto ck;
bk:
            e = r9 + 0x14 + k * 0x34;
            if (e[0] == 5 && *(u32 *)(e + 0x2c) == 0 && e[0x2a] != 0) {
                buf = *(Buf *)data_02119800;
                if (strstr(e + 0x12, gEfxAudioCommonArchiveSkipTag) == 0
                    && strstr(e + 0x12, gEfxAudioEventArchiveSkipTag) == 0
                    && strstr(e + 0x12, gEfxAudioSumnArchiveSkipTag) == 0) {
                    strcat(buf.b, e + 0x12);
                    EfxAudio_RetainArchive((u32 *)(e + 0x2c), buf.b, 0);
                }
            }
            k++;
ck:
            if (k < r9[0x10]) goto bk;
        }
        j++;
cj:
        if (j < ((u8 *)t)[3]) goto bj;
    }
    i++;
ci:
    if (i < 0x10) goto bi;
    if (n->w24 == 5) {
        Mem_ResetAllocMode();
    }
}
