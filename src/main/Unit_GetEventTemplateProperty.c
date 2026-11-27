#include "types.h"
typedef struct {
    u16 f0, f2, f4, f6, f8, fa, fc;
    u16 fe, f10, f12, f14, f16, f18, f1a, f1c, f1e, f20, f22;
    u8 pad24[0xe];
    u8 f32, f33, f34, f35, f36, f37, f38, f39, f3a;
    u8 f3b_0 : 1;
    u8 f3b_1 : 1;
} Rec;
extern u8 *ResourceLoad_GetEntryTemplateData(void *a);
extern u32 Unit_GetBattleSlotProperty(void *a, u32 k);
u32 Unit_GetEventTemplateProperty(void *a, u32 k) {
    u8 *t = ResourceLoad_GetEntryTemplateData(a);
    u32 idx = Unit_GetBattleSlotProperty(a, 0x3f) & 0xff;
    Rec *r;
    if (t == 0 || idx == 0) return 0;
    r = (Rec *)(t + (idx - 1) * 0x3c);
    switch (k) {
    case 1: return r->f32;
    case 2: return r->f33;
    case 3: return r->f34;
    case 4: return r->f35;
    case 5: return r->f36;
    case 6: return r->f37;
    case 7: return r->f38;
    case 8: return r->f39;
    case 9: return r->f3b_1;
    case 10: return r->fe;
    case 11: return r->f10;
    case 12: return r->f12;
    case 13: return r->f14;
    case 14: return r->f16;
    case 15: return r->f18;
    case 16: return r->f1c;
    case 17: return r->f1e;
    case 18: return r->f20;
    case 19: return r->f22;
    default: return 0;
    }
}
