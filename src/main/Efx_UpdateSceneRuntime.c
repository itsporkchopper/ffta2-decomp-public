#include "types.h"
#pragma optimization_level 3
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad[0x14]; } Pad14;

extern u32 data_02128768;
extern u32 gEfxSceneRuntimeControl;
extern struct {
    u8 b0;
    u8 pad[0x33];
    s8 b34;
} gEfxSceneActorAlphaTransitionPhaseStorage;
extern u32 gEfxSceneActorAlphaExclusionsAndValueStorage[];
extern struct {
    s16 h0;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 pad[0x3a9];
    s32 w[30];
} gEfxScenePaletteTransitionControlStorage;
extern const s32 gEfxSceneColorTransitionStep;
typedef struct { u32 n; u32 p[4]; } PN;
typedef struct { V3 *v; u32 p[4]; } PV;
typedef struct { u16 *h; u32 p[4]; } PH;
extern PN gEfxFirstActorPaletteTransitionByteCount[];
extern PV gEfxFirstActorPaletteTransitionSteps[];
extern PV gEfxFirstActorPaletteTransitionValues[];
extern PH gEfxFirstActorPaletteTransitionBuffer[];
extern struct { u8 b; u8 p[0x13]; } data_02128594[];
typedef struct { s32 v; u32 p[7]; } E32;

extern void Efx_SetTextureResourceHeapId(u32);
extern void Mem_SetAllocMode(u32);
extern void EfxMap_UpdateLoads(void);
extern void Efx_ResetTextureResourceHeapSelection(void);
extern void Mem_ResetAllocMode(void);
extern void EfxPool_UpdateLoads(void);
extern s32 EfxCommon_GetScenePlaybackGate(void);
extern void Efx_UpdateInstancesByType(u32);
extern void EfxAux_UpdateSharedPlaybackCurves(void);
extern void UnitActor_LockAlphaFactorByUnit(u32);
extern void UnitActor_UnlockAlphaFactorByUnit(u32);
extern void Battle_SetActorManagerAlphaFactor(s32);
extern u8 *Battle_GetContext(void);
extern void UnitActor_SetColor(void *, u32);
extern void UnitActor_SetAlpha(void *, u32);
extern u32 UnitActor_GetPaletteData(void *, void *, void *);
extern u32 UnitActor_GetPaletteAddress(void *);
extern void TransferQueue_Push(u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(void *, u32);
extern void Map_SetLayerColor(u32, u32);
extern void Map_SetLayerColorIntensity(u32, u32);
extern void Map_SetLayerColorMode(u32, u32);
extern void Map_SetEnvironmentLayerAlpha(u32, u32);
extern s32 Map_GetEnvironmentLayerAlpha(u32);
extern void Mem_FreeAny(void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void EfxAudio_RequestArchiveReleaseAll(void);
extern u32 PaletteHeap_GetMappedAddress(u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, u32);
extern s32 _s32_div_f(s32, s32);

void Efx_UpdateSceneRuntime(void)
{
    u32 k;
    u8 g;
    u8 bl;
    u32 key;
    u8 n;
    u8 oi;
    u32 *list;
    u32 *active;
    u32 sp8;
    u8 *base;
    u32 cnt;
    s32 d;

    Efx_SetTextureResourceHeapId(2);
    Mem_SetAllocMode(4);
    EfxMap_UpdateLoads();
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();
    EfxPool_UpdateLoads();
    data_02128768 = 1;
    if (EfxCommon_GetScenePlaybackGate() != 0) {
        Efx_SetTextureResourceHeapId(0);
        Mem_SetAllocMode(6);
        Efx_UpdateInstancesByType(2);
        EfxAux_UpdateSharedPlaybackCurves();
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
    }
    Efx_UpdateInstancesByType(1);
    Efx_SetTextureResourceHeapId(2);
    Mem_SetAllocMode(4);
    Efx_UpdateInstancesByType(3);
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();

    if (gEfxSceneActorAlphaTransitionPhaseStorage.b0 == 1) {
        n = 0;
        goto c1;
    b1:
        UnitActor_LockAlphaFactorByUnit(key);
        n++;
    c1:
        if ((key = gEfxSceneActorAlphaExclusionsAndValueStorage[n]) != 0) goto b1;
        gEfxSceneActorAlphaTransitionPhaseStorage.b34 = gEfxSceneActorAlphaTransitionPhaseStorage.b34 - 1;
        if (gEfxSceneActorAlphaTransitionPhaseStorage.b34 < 1) {
            gEfxSceneActorAlphaTransitionPhaseStorage.b34 = 1;
            gEfxSceneActorAlphaTransitionPhaseStorage.b0 = 0;
        }
        Battle_SetActorManagerAlphaFactor(gEfxSceneActorAlphaTransitionPhaseStorage.b34);
        n = 0;
        goto c2;
    b2:
        UnitActor_UnlockAlphaFactorByUnit(key);
        n++;
    c2:
        if ((key = gEfxSceneActorAlphaExclusionsAndValueStorage[n]) != 0) goto b2;
    } else if (gEfxSceneActorAlphaTransitionPhaseStorage.b0 == 2) {
        n = 0;
        goto c3;
    b3:
        UnitActor_LockAlphaFactorByUnit(key);
        n++;
    c3:
        if ((key = gEfxSceneActorAlphaExclusionsAndValueStorage[n]) != 0) goto b3;
        gEfxSceneActorAlphaTransitionPhaseStorage.b34 = gEfxSceneActorAlphaTransitionPhaseStorage.b34 + 1;
        if (gEfxSceneActorAlphaTransitionPhaseStorage.b34 > 0x1f) {
            gEfxSceneActorAlphaTransitionPhaseStorage.b34 = 0x1f;
            gEfxSceneActorAlphaTransitionPhaseStorage.b0 = 0;
        }
        Battle_SetActorManagerAlphaFactor(gEfxSceneActorAlphaTransitionPhaseStorage.b34);
        n = 0;
        goto c4;
    b4:
        UnitActor_UnlockAlphaFactorByUnit(key);
        n++;
    c4:
        if ((key = gEfxSceneActorAlphaExclusionsAndValueStorage[n]) != 0) goto b4;
    }

    if (gEfxScenePaletteTransitionControlStorage.f0 == 1) {
        if (gEfxSceneActorAlphaTransitionPhaseStorage.b0 == 0 && gEfxSceneActorAlphaTransitionPhaseStorage.b34 == 1) {
            gEfxSceneActorAlphaTransitionPhaseStorage.b0 = 2;
        }
        gEfxScenePaletteTransitionControlStorage.h0 = gEfxScenePaletteTransitionControlStorage.h0 - *(s32 *)&gEfxSceneColorTransitionStep;
        if (gEfxScenePaletteTransitionControlStorage.h0 <= 0) {
            base = Battle_GetContext();
            list = *(u32 **)(base + 0xc358);
            goto lc;
        lb:
            UnitActor_SetColor(list, 0x7fff);
            UnitActor_SetAlpha(list, 0x1f);
            if (gEfxScenePaletteTransitionControlStorage.f1 == 1) {
                u32 r6 = UnitActor_GetPaletteData(base + 0x1b8 + 0x9c00, list, &sp8);
                TransferQueue_Push(1, UnitActor_GetPaletteAddress(list), sp8, r6);
                UnitActor_SetPaletteUpdatesEnabled(list, 1);
            }
            list = (u32 *)*list;
        lc:
            if (list != 0) goto lb;
            Map_SetLayerColor(0, 0x7fff);
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
            Map_SetLayerColor(2, 0x7fff);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
            Map_SetLayerColor(1, 0x7fff);
            Map_SetEnvironmentLayerAlpha(1, 0x1f);
            Map_SetLayerColorIntensity(1, 0x1f);
            Map_SetLayerColorMode(1, 0);
            k = 0;
            goto dc;
        db:
            {
                if (gEfxFirstActorPaletteTransitionSteps[k].v != 0) {
                    Mem_FreeAny(gEfxFirstActorPaletteTransitionSteps[k].v);
                    gEfxFirstActorPaletteTransitionSteps[k].v = 0;
                }
                if (gEfxFirstActorPaletteTransitionValues[k].v != 0) {
                    Mem_FreeAny(gEfxFirstActorPaletteTransitionValues[k].v);
                    gEfxFirstActorPaletteTransitionValues[k].v = 0;
                }
                if (gEfxFirstActorPaletteTransitionBuffer[k].h != 0) {
                    Mem_FreeAny(gEfxFirstActorPaletteTransitionBuffer[k].h);
                    gEfxFirstActorPaletteTransitionBuffer[k].h = 0;
                }
                MI_CpuFill8(&gEfxFirstActorPaletteTransitionByteCount[k], 0, 0x14);
            }
            k++;
        dc:
            if (k < 0x12) goto db;
            gEfxScenePaletteTransitionControlStorage.f0 = 0;
            EfxAudio_RequestArchiveReleaseAll();
        } else {
            oi = 0;
            active = *(u32 **)(Battle_GetContext() + 0xc358);
            goto ec;
        eb:
            {
                s32 dt = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 a = dt * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 4))[oi].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 8))[oi].v;
                s32 b = dt * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 12))[oi].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 16))[oi].v;
                s32 c = dt * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 20))[oi].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 24))[oi].v;
                d = dt * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 28))[oi].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 32))[oi].v;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 8))[oi].v = a;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 16))[oi].v = b;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 24))[oi].v = c;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 32))[oi].v = d;
                UnitActor_SetColor(active, (u16)((a >> 12 & 0x1f) | ((b >> 12 & 0x1f) << 5) | ((c >> 12 & 0x1f) << 10)));
                UnitActor_SetAlpha(active, (d >> 12) & 0xff);
            }
            if (gEfxScenePaletteTransitionControlStorage.f1 == 1) {
                if (data_02128594[oi].b == 0) {
                    if (GraphicsTransferQueue_ContainsTransfer(PaletteHeap_GetMappedAddress(UnitActor_GetPaletteAddress(active)), (u32)gEfxFirstActorPaletteTransitionBuffer[oi].h) == 0) {
                        data_02128594[oi].b = 1;
                    }
                } else if (data_02128594[oi].b == 1) {
                    k = 0;
                    goto fc;
                fb:
                    {
                        u16 col = gEfxFirstActorPaletteTransitionBuffer[oi].h[k];
                        u8 r = col & 0x1f;
                        g = (col & 0x3e0) >> 5;
                        bl = (col & 0x7c00) >> 10;
                        gEfxFirstActorPaletteTransitionSteps[oi].v[k].x = (gEfxFirstActorPaletteTransitionValues[oi].v[k].x - (r << 12)) / gEfxScenePaletteTransitionControlStorage.h0;
                        gEfxFirstActorPaletteTransitionSteps[oi].v[k].y = (gEfxFirstActorPaletteTransitionValues[oi].v[k].y - (g << 12)) / gEfxScenePaletteTransitionControlStorage.h0;
                        gEfxFirstActorPaletteTransitionSteps[oi].v[k].z = (gEfxFirstActorPaletteTransitionValues[oi].v[k].z - (bl << 12)) / gEfxScenePaletteTransitionControlStorage.h0;
                        gEfxFirstActorPaletteTransitionValues[oi].v[k].x = r << 12;
                        gEfxFirstActorPaletteTransitionValues[oi].v[k].y = g << 12;
                        gEfxFirstActorPaletteTransitionValues[oi].v[k].z = bl << 12;
                    }
                    k++;
                fc:
                    if (k < (((volatile u32 *)&gEfxFirstActorPaletteTransitionByteCount[oi].n)[0] >> 1)) goto fb;
                    data_02128594[oi].b = 2;
                } else if (data_02128594[oi].b == 2) {
                    PV *b88; PV *b8c; PH *b90; PV *e88; PV *e8c; PH *e90; PN *b84; PN *e84;
                    k = 0;
                    goto gc;
                gb:
                    {
                        s32 dt; s32 py; s32 x; s32 y; s32 z; u32 kk;
                        kk = k * 12;
                        b88 = gEfxFirstActorPaletteTransitionSteps;
                        e88 = b88 + oi;
                        dt = *(s32 *)&gEfxSceneColorTransitionStep;
                        b8c = gEfxFirstActorPaletteTransitionValues;
                        e8c = b8c + oi;
                        x = e88->v[k].x * dt + e8c->v[k].x;
                        py = ((V3 *)((u8 *)e8c->v + kk))->y;
                        y = ((V3 *)((u8 *)e88->v + kk))->y * dt + py;
                        z = ((V3 *)((u8 *)e88->v + kk))->z * dt + ((V3 *)((u8 *)e8c->v + kk))->z;
                        e8c->v[k].x = x;
                        e8c->v[k].y = y;
                        e8c->v[k].z = z;
                        b90 = gEfxFirstActorPaletteTransitionBuffer;
                        e90 = b90 + oi;
                        e90->h[k] = (u16)((x >> 12 & 0x1f) | ((y >> 12 & 0x1f) << 5) | ((z >> 12 & 0x1f) << 10));
                    }
                    k++;
                gc:
                    b84 = gEfxFirstActorPaletteTransitionByteCount;
                    e84 = b84 + oi;
                    cnt = e84->n;
                    if (k < (cnt >> 1)) goto gb;
                    {
                        u32 off = oi * 20;
                        TransferQueue_Push(1, UnitActor_GetPaletteAddress(active), *(u32 *)((u8 *)gEfxFirstActorPaletteTransitionBuffer + off), cnt);
                    }
                }
            }
            active = (u32 *)*active;
            oi++;
        ec:
            if (active != 0) goto eb;
            {
                s32 dt = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 a = gEfxScenePaletteTransitionControlStorage.w[0] * dt + gEfxScenePaletteTransitionControlStorage.w[1];
                s32 b = gEfxScenePaletteTransitionControlStorage.w[8] * dt + gEfxScenePaletteTransitionControlStorage.w[9];
                s32 c = gEfxScenePaletteTransitionControlStorage.w[16] * dt + gEfxScenePaletteTransitionControlStorage.w[17];
                gEfxScenePaletteTransitionControlStorage.w[1] = a;
                gEfxScenePaletteTransitionControlStorage.w[9] = b;
                gEfxScenePaletteTransitionControlStorage.w[17] = c;
                Map_SetLayerColor(0, (u16)((a >> 12 & 0x1f) | ((b >> 12 & 0x1f) << 5) | ((c >> 12 & 0x1f) << 10)));
            }
            {
                s32 dt = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 a = gEfxScenePaletteTransitionControlStorage.w[2] * dt + gEfxScenePaletteTransitionControlStorage.w[3];
                s32 b = gEfxScenePaletteTransitionControlStorage.w[10] * dt + gEfxScenePaletteTransitionControlStorage.w[11];
                s32 c = gEfxScenePaletteTransitionControlStorage.w[18] * dt + gEfxScenePaletteTransitionControlStorage.w[19];
                gEfxScenePaletteTransitionControlStorage.w[3] = a;
                gEfxScenePaletteTransitionControlStorage.w[11] = b;
                gEfxScenePaletteTransitionControlStorage.w[19] = c;
                Map_SetLayerColor(2, (u16)((a >> 12 & 0x1f) | ((b >> 12 & 0x1f) << 5) | ((c >> 12 & 0x1f) << 10)));
            }
            {
                s32 dt = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 a = gEfxScenePaletteTransitionControlStorage.w[4] * dt + gEfxScenePaletteTransitionControlStorage.w[5];
                s32 b = gEfxScenePaletteTransitionControlStorage.w[12] * dt + gEfxScenePaletteTransitionControlStorage.w[13];
                s32 c = gEfxScenePaletteTransitionControlStorage.w[20] * dt + gEfxScenePaletteTransitionControlStorage.w[21];
                u16 col;
                gEfxScenePaletteTransitionControlStorage.w[5] = a;
                gEfxScenePaletteTransitionControlStorage.w[13] = b;
                gEfxScenePaletteTransitionControlStorage.w[21] = c;
                col = (a >> 12 & 0x1f) | ((b >> 12 & 0x1f) << 5) | ((c >> 12 & 0x1f) << 10);
                d = gEfxScenePaletteTransitionControlStorage.w[28] * dt + gEfxScenePaletteTransitionControlStorage.w[29];
                gEfxScenePaletteTransitionControlStorage.w[29] = d;
                Map_SetLayerColor(1, col);
                Map_SetEnvironmentLayerAlpha(1, (d >> 12) & 0xff);
            }
        }
    }

    switch (gEfxSceneRuntimeControl) {
    case 0:
        return;
    case 1: {
        s8 v = Map_GetEnvironmentLayerAlpha(1);
        v = v - 1;
        if (v <= 1) v = 1;
        Map_SetEnvironmentLayerAlpha(1, (u8)v);
        break;
    }
    case 2: {
        s8 v = Map_GetEnvironmentLayerAlpha(1);
        v = v + 1;
        if (v > 0x1f) {
            gEfxSceneRuntimeControl = 0;
            v = 0x1f;
        }
        Map_SetEnvironmentLayerAlpha(1, (u8)v);
        break;
    }
    }
}
