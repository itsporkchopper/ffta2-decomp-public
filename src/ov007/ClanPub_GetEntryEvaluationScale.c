#include "types.h"

typedef struct {
    u8 rows[10][3];
    u8 reserved[2];
} ClanPubEntryEvaluationScaleTable;

const ClanPubEntryEvaluationScaleTable gClanPubEntryEvaluationScaleOverrideTableStorage = {{
    { 0, 0, 0 },
    { 0, 0, 100 },
    { 0, 105, 0 },
    { 0, 0, 120 },
    { 0, 120, 0 },
    { 0, 0, 0 },
    { 0, 0, 90 },
    { 0, 90, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
}, { 0, 0 }};

extern BOOL SaveData_GetByteVariable(u32 variableIndex);
extern u32 _ffltu(u32 v);
extern u32 _ffixu(u32 v);
extern u32 _fmul(u32 a, u32 b);

u16 ClanPub_GetEntryEvaluationScale(u8 *entryMetadata, u8 *scaleColumn)
{
    s32 scaleValue = entryMetadata[0x2e];
    u32 overrideScale = gClanPubEntryEvaluationScaleOverrideTableStorage.rows[scaleValue % 10][(u32)scaleColumn];
    if (overrideScale != 0) {
        scaleValue = overrideScale;
    }
    if (SaveData_GetByteVariable(4) == 0) {
        return _ffixu(_ffltu(scaleValue));
    }
    return _ffixu(_fmul(0x3fc00000, _ffltu(scaleValue)));
}
