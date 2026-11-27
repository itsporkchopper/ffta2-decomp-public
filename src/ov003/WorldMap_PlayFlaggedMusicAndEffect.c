#include "types.h"

typedef struct H { u32 w0; u32 w4; u32 w8; } H;
typedef struct G { u8 pad0[0x1c4]; H *p1c4; u8 pad1[0x8470 - 0x1c8]; void *p8470; } G;
typedef struct N {
    u16 h0; u16 h2; u32 w4; u32 w8; u32 wc; u32 w10; u8 pad[0x44 - 0x14];
    u32 w44; u32 w48; u32 w4c;
} N;
extern G *gWorldMap;
extern s32 SaveData_GetFlag(u32 a);
extern void SaveData_SetFlag(u32 a, u32 b);
extern void WorldMap_FadeOutAndUnloadMusic(u32 *a, u32 b);
extern void *EventAudio_LoadMidi(u32 a);
extern s32 SndPlayer_FinishArchiveLoad(void *a);
extern void SndPlayer_Start(void *a, u32 b);
extern N *WorldMap_AllocateEffectSlot(void);
extern u32 EfxCommon_CreateInstanceHandleThunk(u32 a, void *b, void *c);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(u32 a, u32 b);
extern s32 Efx_GetHandleStatus(u32 a);
extern void WorldMap_ReleaseEffectSlot(N *a);

u32 WorldMap_PlayFlaggedMusicAndEffect(u32 *a)
{
    N *n;
    if (SaveData_GetFlag(0x2c) != 0) {
    WorldMap_FadeOutAndUnloadMusic(a, 0x1e);
    gWorldMap->p8470 = EventAudio_LoadMidi(0x30);
    for (;;) {
        if (SndPlayer_FinishArchiveLoad(gWorldMap->p8470) != 0) break;
        ((void (*)(u32))a[3])(1);
    }
    SndPlayer_Start(gWorldMap->p8470, 0);
    SaveData_SetFlag(0x2c, 0);
    n = WorldMap_AllocateEffectSlot();
    n->w44 = 0x1000;
    n->h2 = 1;
    n->w4c = 0x1f;
    n->w4 = gWorldMap->p1c4->w4;
    n->w8 = gWorldMap->p1c4->w8;
    n->w48 = 0x15fd8;
    n->w10 = EfxCommon_CreateInstanceHandleThunk(0xf, &n->pad[0], &n->w4c);
    EfxCommon_StartCachedInstanceSequenceFromByteId(n->w10, 1);
    goto cond;
body:
    ((void (*)(u32))a[3])(1);
cond:
    if (Efx_GetHandleStatus(n->w10) != 5) goto body;
    WorldMap_ReleaseEffectSlot(n);
    return 1;
    } else {
        return 0;
    }
}
