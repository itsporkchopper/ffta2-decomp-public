#include "types.h"
typedef struct { u8 b0; u8 p[0x12]; u8 b13; } C;
typedef struct { u8 p[9]; u8 b9; } D;
extern C *SystemData_GetMenuEntryDefinition(u32 id);
extern void *SystemData_GetTable(s32 n);
extern u8 *SaveData_GetUnitRosterBase(void);
extern D *SystemData_GetAdjustmentRecord(u32 id);
extern s32 ItemMenu_IsAuctionPriceAdjustmentActive(void);
extern float _ffltu(u32 v);
extern u32 _ffixu(float v);
u32 MenuWidget_GetEntryRequiredAmount(u32 id, s32 flag)
{
    C *c;
    float f;
    u32 v;
    u32 t;
    D *d;
    float x;
    c = SystemData_GetMenuEntryDefinition(id);
    if (c == 0) return 0;
    t = c->b0;
    if (t == 4) v = c->b13 * 10; else v = c->b13 * 100;
    if (v > 9999) v = 9999;
    if (t == 4) return v;
    if (v == 0) return 0;
    if (flag != 0) {
        f = 1.0f;
        if (SystemData_GetTable(12) != 0) {
            d = SystemData_GetAdjustmentRecord(SaveData_GetUnitRosterBase()[0x2000 + 0x5e8]);
            if (d->b9 != 0) {
                f = (float)(100 - d->b9) / 100.0f;
            }
        }
        if (ItemMenu_IsAuctionPriceAdjustmentActive() != 0) f *= 0.5f;
        if (f != 1.0f) {
            x = _ffltu(v);
            x *= f;
            v = _ffixu(x);
            if (v == 0) v = 1;
        }
    }
    return v;
}
