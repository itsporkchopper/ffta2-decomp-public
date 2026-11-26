#include "types.h"

typedef struct {
    u32 pad0 : 28;
    s32 f28 : 1;
} AbilityListQueryView;

typedef struct {
    u16 abilityId;
    u8 pad2[3];
    u8 f0 : 4;
    u8 flag : 1;
    u8 one : 1;
    u8 f6 : 2;
    u8 pad6[2];
} AbilityListRowView;

typedef struct {
    u8 pad[1];
    u8 progressIndex;
} AbilityProgressRecordView;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern AbilityProgressRecordView *SystemData_GetRAbilityEntry(u32 id);
extern s32 Unit_TestAbilityLearningFilter(void *w, s32 id, s32 a, AbilityListQueryView *f, s32 *out);

u32 Unit_BuildRAbilityRows(u32 clearRowCount, AbilityListRowView *out, void *unit, AbilityListQueryView *query)
{
    u32 cnt = 0;
    u32 equippedAbilityId = 0;
    u32 id;
    s32 buf;

    if (out != 0) {
        MI_CpuFill8(out, 0, clearRowCount << 3);
    }
    if (unit != 0) {
        equippedAbilityId = (u16)Unit_GetProperty(unit, 0x28);
    }
    id = 0x336;
    goto cond;
body:
    if (SystemData_GetRAbilityEntry(id)->progressIndex == 0xff) goto next;
    buf = 0;
    if (query->f28 == 0 && equippedAbilityId != id) goto next;
    if (Unit_TestAbilityLearningFilter(unit, id, 0, query, &buf) == 0) goto next;
    out[cnt].abilityId = id;
    out[cnt].flag = buf;
    out[cnt].one = 1;
    cnt = (u16)(cnt + 1);
next:
    id = (u16)(id + 1);
cond:
    if (id <= 0x352) goto body;
    return cnt;
}
