#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 w18;
    u8 pad1c[0x104 - 0x1c];
    u32 w104;
    u32 w108;
} G;

typedef struct {
    u32 pad[2];
    u32 w8;
} W;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} R;

extern G *gTitle;
extern R *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(void *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ShowTree(void *a);
extern W *UiElement_FindById(void *a, u32 b);
extern void func_020afbc0(void *a, u32 b);
extern void UiElement_UpdateImagePolygonIds(void *a);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 Title_HandleImageGroupWindowMessage(u8 *a, u32 *b)
{
    switch (*b) {
    case 1: {
        R *r;
        u32 v = gTitle->w18;
        if (a == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(a + 0x24, v, 0, a);
        }
        UiObj_SetRect(a, r->h4, r->h6, r->h8, r->ha);
        UiObj_ShowTree(a);
        break;
    }
    case 8: {
        W *w = UiElement_FindById(a + 0x24, 0);
        func_020afbc0(w, gTitle->w104 & 0xff);
        UiElement_UpdateImagePolygonIds(w);
        break;
    }
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
