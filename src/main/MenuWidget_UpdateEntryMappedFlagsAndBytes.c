#include "types.h"
typedef struct { u16 id; u8 v, f; } Ent;
typedef struct { u8 p[3]; u8 n; Ent e[4]; } S;
typedef struct { u8 p[3]; u8 b3; } R;
typedef struct { u8 p[0x20]; u8 b20; } T;
extern u8 *SaveData_GetMainBlock(void);
extern s32 SystemData_GetTable(u32 v);
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern u32 MenuWidget_ExpandEntryMappingSelector(u32 v, u16 *out);
extern u32 MenuWidget_FindFirstEntryMappedToValue(u32 id, s32 f);
extern void SaveData_SetByteVariable(u16 a, u32 b);
extern void SaveData_SetFlag(u16 a, u32 b);
#pragma opt_loop_invariants off
void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 id, u32 val, s32 flag)
{
    S *s = (S *)(SaveData_GetMainBlock() + 0x3390);
    R *r;
    u32 x;
    u16 a;
    u16 buf[6];
    u16 b;
    u32 cnt;
    u32 m;
    u32 k;
    if (SystemData_GetTable(0xb) == 0) {
        u32 n = s->n;
        Ent *e;
        if (n >= 4) return;
        e = s->e;
        *(u16 *)((u8 *)e + n * 4) = id;
        e[n].v = val;
        e[n].f = flag;
        s->n++;
        return;
    }
    r = MenuWidget_GetSavedEntryRecord(id);
    if (flag != 0) {
        if (r->b3 != 0) MenuWidget_UpdateEntryMappedFlagsAndBytes(id, val, 0);
    } else {
        r->b3 = 0;
    }
    cnt = MenuWidget_ExpandEntryMappingSelector(val, buf);
    k = 0;
    goto c0;
b0:
    x = buf[k];
    a = x + 0xe4;
    b = x + 0x58d;
    m = MenuWidget_FindFirstEntryMappedToValue(x, 1);
    if (flag != 0) {
        if (id < m) {
            SaveData_SetByteVariable(a, SystemData_GetMenuEntryDefinition(id)->b20);
            SaveData_SetFlag(b, 1);
        }
    } else if (m == 0xffff) {
        SaveData_SetByteVariable(a, 0);
        SaveData_SetFlag(b, 0);
    } else {
        SaveData_SetByteVariable(a, SystemData_GetMenuEntryDefinition(m)->b20);
        SaveData_SetFlag(b, 1);
    }
    k++;
c0:
    if ((s32)k < (s32)cnt) goto b0;
    if (flag != 0) r->b3 = val;
}
