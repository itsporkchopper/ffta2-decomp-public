#include "types.h"
typedef struct { u8 pad[0x24]; u8 b24[0x58]; u8 b7c; } O;
typedef struct { u32 id; u32 *p; } M;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } R;
extern R *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void *UiElement_FindById(void *a, s32 b);
extern void UiText_SetMessage(void *a, u32 b, s32 c);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(void *o);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryResultsMessageChild(O *o, M *m)
{
    R *r;
    u32 k;
    switch (m->id) {
    case 1:
        k = m->p[0];
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(o->b24, k, 3, o);
        }
        UiText_SetMessage(UiElement_FindById(o->b24, 7), 0xaff9, 0);
        o->b7c = 3;
        UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
        UiObj_ShowTree(o);
        break;
    case 5:
        o->b7c = 4;
        break;
    case 6:
        o->b7c = 6;
        break;
    default:
        Stub_ReturnZero(o, 0);
        return;
    }
    return 0;
}
