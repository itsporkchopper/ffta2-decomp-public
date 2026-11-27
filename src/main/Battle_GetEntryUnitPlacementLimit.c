#include "types.h"

typedef struct { u32 pad : 14; s32 f : 1; } Fl;
extern u8 EventScript_GetEntryDataHeaderValue(s32);
extern u8 *BattleSlot_GetArray(void);
extern Fl *SaveData_GetSecondaryBlockThunk(void);
extern void *BattleSlot_GetProperty(void *, s32);
extern u32 Unit_GetProperty(void *, s32);

static inline BOOL z6(void *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t40(void *o) { return (Unit_GetProperty(o, 8) & 0x40) != 0; }
static inline BOOL nz4(void *o) { return Unit_GetProperty(o, 4) != 0; }
static inline BOOL t1(void *o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
static inline BOOL t4(void *o) { return (Unit_GetProperty(o, 8) & 4) != 0; }
static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }

u32 Battle_GetEntryUnitPlacementLimit(void)
{
    u32 r = EventScript_GetEntryDataHeaderValue(1) & 0xff;
    u8 *p = BattleSlot_GetArray();
    s32 i;
    if (SaveData_GetSecondaryBlockThunk()->f) {
        i = 0;
        goto cond;
    body:
        {
            void *o = BattleSlot_GetProperty(p, 0x4a);
            s32 a, b;
            if (z6(o)) goto next;
            if (t40(o)) goto next;
            if (!nz4(o)) goto next;
            a = 0;
            b = 0;
            if (!t1(o)) {
                if (!t4(o)) b = 1;
            }
            if (b) {
                if (!t20(o)) a = 1;
            }
            if (a) {
                if (r > 1) r = (r - 1) & 0xff;
            }
        }
    next:
        i++;
        p += 0x48;
    cond:
        if (i < 0x12) goto body;
    }
    return r;
}
