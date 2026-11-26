#include "types.h"
typedef struct {
    u8 pad0[0x78];
    u32 g0 : 7;
    u32 g7 : 1;
    u32 gr : 24;
    u8 f7c;
    u8 pad7d[3];
    u32 h0 : 1;
    u32 h1 : 2;
    u32 h3 : 1;
    s32 h4 : 1;
    u32 hr : 27;
    u16 f84;
    u16 pad86;
    u32 f88;
} O;
typedef struct {
    s32 type;
    u16 *p;
} M;
extern void func_ov007_0213d30c(O *a, u16 b);
extern void func_ov007_0213d3a8(O *a);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern u32 Stub_ReturnZero(void *, s32);
extern void UiObj_Destroy(void *);
u32 MenuWidget_HandleMessageRequestHostMessage(O *a, M *m)
{
    u16 *p;
    switch (m->type) {
    case 1:
        p = m->p;
        a->f7c = 0x18;
        *(u32 *)((u8 *)a + 0x80) = 0;
        a->f84 = *p;
        a->f88 = 0;
        UiObj_SetRect(a, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(a);
        break;
    case 5:
        func_ov007_0213d30c(a, a->f84);
        if (a != 0) a->g7 = 0;
        a->h0 = 1;
        break;
    case 8:
        if (a->f88 != 0) {
            func_ov007_0213d3a8(a);
            if (a->f88 == 0) {
                a->h0 = 0;
                a->h3 = 1;
                if (a != 0) a->g7 = 1;
                if (a->h4 != 0) {
                    UiObj_Destroy(a);
                    a->h4 = 0;
                }
            }
        }
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
