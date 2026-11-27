#include "types.h"

typedef struct R {
    u8 pad0[4];
    s16 s4;
    s16 s6;
    u16 u8;
    u16 ua;
} R;

typedef struct G {
    u8 pad[0x1c];
    u32 f1c;
} G;

extern G *gWorldMapMiniRuntimeState;
extern R *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern s32 Stub_ReturnZero(void *, u32);

s32 WorldMapMini_HandleBaseWindowMessage(u8 *a, u32 *b)
{
    if (*b == 1) {
        R *r;
        u32 f = gWorldMapMiniRuntimeState->f1c;
        if (a == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(a + 0x24, f, 0, a);
        }
        UiObj_SetRect(a, r->s4, r->s6, r->u8, r->ua);
        UiObj_ShowTree(a);
    } else {
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
