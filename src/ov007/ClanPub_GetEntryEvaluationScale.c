#include "types.h"

typedef struct T3 { u8 a, b, c; } T3;
extern T3 gClanPubEntryEvaluationScaleOverrideTableStorage[];
extern BOOL SaveData_GetByteVariable(u32 v);
extern u32 _ffltu(u32 v);
extern u32 _ffixu(u32 v);
extern u32 _fmul(u32 a, u32 b);

u16 ClanPub_GetEntryEvaluationScale(u8 *a, u8 *b)
{
    u8 *d = (u8 *)gClanPubEntryEvaluationScaleOverrideTableStorage;
    s32 v = a[0x2e];
    u32 t = (d + (v % 10) * 3)[(u32)b];
    if (t != 0) {
        v = t;
    }
    if (SaveData_GetByteVariable(4) == 0) {
        return _ffixu(_ffltu(v));
    }
    return _ffixu(_fmul(0x3fc00000, _ffltu(v)));
}
