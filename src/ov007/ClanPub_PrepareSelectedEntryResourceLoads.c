#include "types.h"

typedef struct E {
    u16 id;
    u8 pad2[2];
    u8 n;
    u8 f5;
    u8 pad6[2];
    u32 ptr[6];
    u8 padx[0x7c - 0x20];
} E;
typedef struct Sx {
    u8 pad0[0x82];
    u8 count;
    u8 idx;
    u8 pad1[0x8c - 0x84];
    u16 ids[10];
    u8 pad5[0xa8 - 0xa0];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u8 pad3[0xcc - 0xac];
    E ents[1];
} Sx;

extern E *ClanPub_GetSelectedEntry(Sx *a);
extern void MenuWidget_ClearEntryUnitAssignmentsThunk(u32 id);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern u32 ClanPub_BeginEntryResourceLoads(u32 id);
extern void MapCursor_SetSuspended(u32 a);

void ClanPub_PrepareSelectedEntryResourceLoads(Sx *a)
{
    E *e = ClanPub_GetSelectedEntry(a);
    MenuWidget_ClearEntryUnitAssignmentsThunk(e->id);
    if (a->b0 != 0) {
        ResourceLoad_ReleaseEntryDataPair();
        a->b0 = 0;
    }
    a->b0 = ClanPub_BeginEntryResourceLoads(e->id);
    MapCursor_SetSuspended(0);
}
